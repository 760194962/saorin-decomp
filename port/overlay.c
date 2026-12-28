/* The controller, turned into the keys and the mouse the program reads (input_update in match/input.c):
 *   arrows              the d-pad
 *   Enter               A           (the left button counts as Enter too)
 *   Backspace           B           (as the right button; LVNSX.EXE reads Escape)
 * The left stick is the pointer, drawn here since the Switch has no cursor; while it is out A and B are the
 * mouse buttons.  A finger is the mouse (SDL does that).
 * The window's menu bar has no place here: - or + (F1 on a keyboard) opens its items as a list. */
#include "overlay.h"
#include "guest.h"
#include "font.h"
#include <string.h>

#ifdef LVNSX
#define CANCEL_KEY 0x1b
#else
#define CANCEL_KEY 0x08
#endif
enum { VK_OK = 0x0d, VK_CANCEL = CANCEL_KEY, VK_LEFT_ = 0x25, VK_UP_ = 0x26, VK_RIGHT_ = 0x27, VK_DOWN_ = 0x28 };

static SDL_GameController *s_ctl;
static uint8_t s_held[256];      /* 1: as a key, 2: as a mouse button */
static float s_ax, s_ay;         /* left stick, -1..1 */
static int s_pointer;            /* the stick has the pointer: draw it, until something else takes over */
static int s_scale;
static char s_notice[96];
static uint32_t s_notice_until;

/* ---- the menu ---- */
#ifdef LVNSX
/* names as in the exe's menu MAX_MENU and its dialog MAX_DIALOG; 1003.. are the dialog's check boxes */
static const struct { int id, menus; const char *name; } k_items[] = {
    { 1003,  1, "音楽演奏" },
    { 1002,  1, "ＰＣＭ演奏" },
    { 1005,  1, "マウス移動" },
    { 1,     1, "画面の拡大" },
    { 40050, 1, "終了" },
    { 0,     1, "メニューを閉じる" },
};
#define IS_CHECK(id) ((id) >= 1000 && (id) < 1010)
#else
/* names as in the exe's own menus (resources 101, 102, 103) */
static const struct { int id, menus; const char *name; } k_items[] = {   /* menus: 1 the program, 2 card game, 4 race */
    { 40004, 7, "効果音" },
    { 40005, 7, "曲" },
    { 40007, 2, "ポイント制" },
    { 40002, 4, "持ち金を初期化する" },
    { 40009, 2, "ボーナスＣＧを見る" },
    { 40008, 4, "ボーナスＣＧを見る" },
    { 1,     7, "画面の拡大" },
    { 40003, 7, "ゲームを終了する" },
    { 0,     7, "メニューを閉じる" },
};
#define IS_CHECK(id) ((id) == 40004 || (id) == 40005 || (id) == 40007)
#endif
static int s_open, s_sel;
static int items(int *out) {
    int n = 0, bit = 1 << (rc_menu() - 101);
    for (int i = 0; i < (int)(sizeof k_items / sizeof *k_items); i++) if (k_items[i].menus & bit) out[n++] = i;
    return n;
}
enum { MX = 170, MW = 300, MY = 90, ROW = 34 };

static void choose(void) {
    int it[16], n = items(it);
    if (s_sel >= n) return;
    int id = k_items[it[s_sel]].id;
    if (id == 1) { s_scale = (s_scale + 1) % 3; rc_apply_video(); return; }
    if (id) rc_command(id);
    if (!IS_CHECK(id)) s_open = 0;
}
static void menu_key(int vk) {
    int it[16], n = items(it);
    if (vk == VK_UP_) s_sel = (s_sel + n - 1) % n;
    else if (vk == VK_DOWN_) s_sel = (s_sel + 1) % n;
    else if (vk == VK_OK) choose();
    else if (vk == VK_CANCEL) s_open = 0;
}

static void hold(int vk, int down) {
    if (!down == !s_held[vk]) return;
    int how = s_held[vk];
    if (down) {
        how = s_pointer && (vk == VK_OK || vk == VK_CANCEL) ? 2 : 1;
        if (how == 1) s_pointer = 0;
    }
    s_held[vk] = (uint8_t)(down ? how : 0);
    if (how == 1) rc_vk(vk, down);
    else if (vk == VK_OK) rc_lclick(down);
    else rc_rclick(down);
}
static void toggle_menu(void) {
    s_open = !s_open;
    s_sel = 0;
    if (s_open) {
        for (int vk = 0; vk < 256; vk++) hold(vk, 0);
        rc_release_keys();
    }
}

static float axis(int v) {
    float f = (float)v / 32767.0f;
    return f > -0.25f && f < 0.25f ? 0.0f : f;
}

void ov_tick(void) {
    static float fx, fy;
    static uint32_t last;
    uint32_t now = SDL_GetTicks(), dt = now - last;
    if (dt < 8) return;
    last = now;
    if ((s_ax == 0 && s_ay == 0) || s_open) return;
    if (dt > 50) dt = 50;
    int mx, my; rc_mouse_get(&mx, &my);
    if (!s_pointer || mx != (int)fx || my != (int)fy) { fx = (float)mx; fy = (float)my; }   /* from where it is now */
    if (!s_pointer && mx == 0 && my == 0) { fx = 320; fy = SCR_H / 2; }   /* never moved yet */
    s_pointer = 1;
    fx += s_ax * 0.42f * (float)dt; fy += s_ay * 0.42f * (float)dt;
    if (fx < 0) fx = 0;
    if (fx > 639) fx = 639;
    if (fy < 0) fy = 0;
    if (fy > SCR_H - 1) fy = SCR_H - 1;
    rc_mouse_move((int)fx, (int)fy);
}

static int vk_of_button(int b) {
#ifdef __SWITCH__
    /* SDL names buttons by Xbox position; the Switch's labels are the other way round */
    if (b == SDL_CONTROLLER_BUTTON_A) b = SDL_CONTROLLER_BUTTON_B;
    else if (b == SDL_CONTROLLER_BUTTON_B) b = SDL_CONTROLLER_BUTTON_A;
#endif
    switch (b) {
    case SDL_CONTROLLER_BUTTON_A: return VK_OK;
    case SDL_CONTROLLER_BUTTON_B: return VK_CANCEL;
    case SDL_CONTROLLER_BUTTON_DPAD_UP: return VK_UP_;
    case SDL_CONTROLLER_BUTTON_DPAD_DOWN: return VK_DOWN_;
    case SDL_CONTROLLER_BUTTON_DPAD_LEFT: return VK_LEFT_;
    case SDL_CONTROLLER_BUTTON_DPAD_RIGHT: return VK_RIGHT_;
    default: return 0;
    }
}

int ov_event(const SDL_Event *e) {
    switch (e->type) {
    case SDL_CONTROLLERDEVICEADDED:
        if (!s_ctl) s_ctl = SDL_GameControllerOpen(e->cdevice.which);
        return 1;
    case SDL_CONTROLLERDEVICEREMOVED:
        if (s_ctl && SDL_GameControllerFromInstanceID(e->cdevice.which) == s_ctl) {
            SDL_GameControllerClose(s_ctl);
            s_ctl = NULL;
            for (int vk = 0; vk < 256; vk++) hold(vk, 0);
            s_ax = s_ay = 0;
            for (int i = 0; i < SDL_NumJoysticks() && !s_ctl; i++)   /* another one is still there */
                if (SDL_IsGameController(i)) s_ctl = SDL_GameControllerOpen(i);
        }
        return 1;
    case SDL_CONTROLLERBUTTONDOWN: case SDL_CONTROLLERBUTTONUP: {
        int down = e->type == SDL_CONTROLLERBUTTONDOWN, b = e->cbutton.button, vk = vk_of_button(b);
        if (down && (b == SDL_CONTROLLER_BUTTON_START || b == SDL_CONTROLLER_BUTTON_BACK)) toggle_menu();
        else if (vk && s_open) { if (down) menu_key(vk); }
        else if (vk) hold(vk, down);
        return 1;
    }
    case SDL_CONTROLLERAXISMOTION:
        if (e->caxis.axis == SDL_CONTROLLER_AXIS_LEFTX) s_ax = axis(e->caxis.value);
        else if (e->caxis.axis == SDL_CONTROLLER_AXIS_LEFTY) s_ay = axis(e->caxis.value);
        return 1;
    case SDL_KEYDOWN:
        if (e->key.keysym.sym == SDLK_F1) { if (!e->key.repeat) toggle_menu(); return 1; }
        if (!s_open) return 0;
        switch (e->key.keysym.sym) {
        case SDLK_UP: menu_key(VK_UP_); break;
        case SDLK_DOWN: menu_key(VK_DOWN_); break;
        case SDLK_RETURN: case SDLK_SPACE: case SDLK_x: menu_key(VK_OK); break;
        case SDLK_BACKSPACE: case SDLK_ESCAPE: case SDLK_z: menu_key(VK_CANCEL); break;
        default: break;
        }
        return 1;
    case SDL_MOUSEBUTTONDOWN:
        s_pointer = 0;
        if (s_open) {
            int x, y, it[16], n = items(it);
            rc_mouse_at(e->button.x, e->button.y, &x, &y);
            if (x < MX || x >= MX + MW || y < MY || y >= MY + n * ROW) s_open = 0;
            else { s_sel = (y - MY) / ROW; choose(); }
            return 1;
        }
        return 0;
    case SDL_MOUSEMOTION:
        s_pointer = 0;
        return s_open;
    default:
        return 0;
    }
}

/* ---- drawing ---- */
static void print(uint32_t *p, int x, int y, uint32_t colour, const char *utf8) {
    char s[160];
    wa_text_from_utf8(s, sizeof s, utf8);
    wa_text_draw(p, 640, SCR_H, x, y, s, 80, 20, 20, colour, 0xff000000u);
}
static void shade(uint32_t *p, int x, int y, int w, int h) {
    for (int j = y; j < y + h; j++)
        for (int i = x; i < x + w; i++) p[j * 640 + i] = 0xff000000u | ((p[j * 640 + i] >> 2) & 0x3f3f3fu);
}
static void draw_menu(uint32_t *p) {
    static const char *const scale[] = { "なめらか", "くっきり", "整数倍" };
    int it[16], n = items(it);
    if (s_sel >= n) s_sel = n - 1;
    shade(p, MX - 16, MY - 10, MW + 32, n * ROW + 16);
    for (int i = 0; i < n; i++) {
        int id = k_items[it[i]].id, y = MY + i * ROW + 5;
        uint32_t c = i == s_sel ? 0xffffe060u : 0xffffffffu;
        print(p, MX, y, c, k_items[it[i]].name);
        const char *v = id == 1 ? scale[s_scale] : IS_CHECK(id) ? rc_menu_checked(id) ? "オン" : "オフ" : NULL;
        if (v) print(p, MX + 210, y, c, v);
    }
}
static void draw_pointer(uint32_t *p) {
    int x0, y0; rc_mouse_get(&x0, &y0);
    for (int r = 0; r < 20; r++)
        for (int c = 0; c <= r * 2 / 3; c++) {
            int x = x0 + c, y = y0 + r;
            if (x < 0 || x > 639 || y < 0 || y > SCR_H - 1) continue;
            p[y * 640 + x] = (c == 0 || c == r * 2 / 3 || r == 19) ? 0xff000000u : 0xffffffffu;
        }
}
void ov_draw(uint32_t *p) {
    if (s_open) draw_menu(p);
    else if (s_pointer) draw_pointer(p);
    if (ov_notice_active()) { shade(p, 0, 0, 640, 30); print(p, 10, 5, 0xffffffffu, s_notice); }
}

int  ov_is_open(void) { return s_open; }
int  ov_cursor_active(void) { return s_pointer; }
int  ov_scale_mode(void) { return s_scale; }
void ov_notice(const char *m) { fprintf(stderr, "%s\n", m); snprintf(s_notice, sizeof s_notice, "%s", m); s_notice_until = SDL_GetTicks() + 4000; }
int  ov_notice_active(void) { return s_notice[0] && (int32_t)(s_notice_until - SDL_GetTicks()) > 0; }
