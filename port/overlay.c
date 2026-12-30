/* The controller, turned into the keys and the mouse the program reads (input_update in match/input.c):
 *   arrows              the d-pad
 *   Enter               A           (the left button counts as Enter too)
 *   Backspace           B           (as the right button; LVNSX.EXE reads Escape)
 * The left stick is the pointer, drawn here since the Switch has no cursor; while it is out A and B are the
 * mouse buttons.  A finger is the mouse (SDL does that).
 * The window's menu bar has no place here: - or + (F1 on a keyboard) opens its items as a list. */
#include "overlay.h"
#include "guest.h"
#include "audio.h"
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
enum { ID_BGM = 3, ID_SE, ID_SAVE, ID_LOAD };   /* the port's own; 1 and 2 are the scaling and the font */
#ifdef LVNSX
/* names as in the exe's menu MAX_MENU and its dialog MAX_DIALOG; 1003.. are the dialog's check boxes */
static const struct { int id, menus; const char *name; } k_items[] = {
    { ID_SAVE, 1, "保存" },
    { ID_LOAD, 1, "読み込み" },
    { 1003,  1, "音楽演奏" },
    { 1002,  1, "ＰＣＭ演奏" },
    { ID_BGM, 1, "曲の音量" },
    { ID_SE,  1, "効果音の音量" },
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
    { ID_BGM, 7, "曲の音量" },
    { ID_SE,  7, "効果音の音量" },
    { 40007, 2, "ポイント制" },
    { 40002, 4, "持ち金を初期化する" },
    { 40009, 2, "ボーナスＣＧを見る" },
    { 40008, 4, "ボーナスＣＧを見る" },
    { 2,     7, "フォント" },
    { 1,     7, "画面の拡大" },
    { 40003, 7, "ゲームを終了する" },
    { 0,     7, "メニューを閉じる" },
};
#define IS_CHECK(id) ((id) == 40004 || (id) == 40005 || (id) == 40007)
#endif
static int s_open, s_sel;
static int s_vol[2] = { 10, 10 };  /* music, effects: 0..10 */
static int s_page;                 /* 0 the menu, or ID_SAVE, ID_LOAD: the list of the slots */
static void (*s_then)(int);        /* a question of the menu itself: what a yes does */
static int s_then_arg;
static void hold(int vk, int down);
#define FONT_ITEM 2              /* the original's 40006 opened a list of the fonts of the PC */
static int items(int *out) {
#ifdef LVNSX
    if (s_page) return LV_SLOTS + 1;   /* and the way back */
#endif
    int n = 0, bit = 1 << (rc_menu() - 101);
    for (int i = 0; i < (int)(sizeof k_items / sizeof *k_items); i++) if (k_items[i].menus & bit) out[n++] = i;
    return n;
}

/* what the menu keeps for the next time: the way of scaling and the font's file name, in <save>/port.cfg */
static char s_cfg[1100];
static void cfg_save(void) {
    FILE *f = s_cfg[0] ? fopen(s_cfg, "w") : NULL;
    if (f) { fprintf(f, "scale %d\nbgm %d\nse %d\nfont %s\n", s_scale, s_vol[0], s_vol[1], wa_font_name(wa_font_current())); fclose(f); }
}
void ov_init(const char *save_dir) {
    char l[300]; int v;
    snprintf(s_cfg, sizeof s_cfg, "%s/port.cfg", save_dir);
    { int x, y; const char *e = getenv("RC_POINTER");   /* tests: the stick's pointer at x,y, without a stick */
      if (e && sscanf(e, "%d,%d", &x, &y) == 2) { rc_mouse_move(x, y); s_pointer = 1; } }
    FILE *f = fopen(s_cfg, "r");
    if (!f) return;
    while (fgets(l, sizeof l, f)) {
        l[strcspn(l, "\r\n")] = 0;
        if (!strncmp(l, "scale ", 6)) { v = l[6] - '0'; if (v >= 0 && v < 3) s_scale = v; }
        else if (sscanf(l, "bgm %d", &v) == 1) s_vol[0] = v < 0 ? 0 : v > 10 ? 10 : v;
        else if (sscanf(l, "se %d", &v) == 1) s_vol[1] = v < 0 ? 0 : v > 10 ? 10 : v;
        else if (!strncmp(l, "font ", 5))
            for (int i = 0; i < wa_font_count(); i++) if (!strcmp(wa_font_name(i), l + 5)) wa_font_select(i);
    }
    fclose(f);
    audio_port_volume(s_vol[0], s_vol[1]);
}

/* ---- a message box ---- */
static struct { int on, buttons, sel, answer, lines; char line[8][80]; const char *name[2]; } s_ask;
enum { AX = 90, AW = 460, AROW = 28 };
static int ask_top(void) { return (SCR_H - (s_ask.lines * AROW + 60)) / 2; }
void ov_ask(const char *sjis, int buttons, int yes_no) {
    memset(&s_ask, 0, sizeof s_ask);
    s_then = NULL;
    s_ask.on = 1; s_ask.buttons = buttons; s_ask.answer = -1; s_ask.lines = 1;
    s_ask.name[0] = yes_no ? "はい" : "ＯＫ"; s_ask.name[1] = yes_no ? "いいえ" : "キャンセル";
    int n = 0, l = 0;
    for (const unsigned char *p = (const unsigned char *)sjis; *p; ) {
        int w = ((*p >= 0x81 && *p <= 0x9f) || (*p >= 0xe0 && *p <= 0xfc)) && p[1] ? 2 : 1;
        if (*p == '\n' || n + w > 44) {
            if (l == 7) break;
            l++; n = 0;
            if (*p == '\n') { p++; continue; }
        }
        while (w--) s_ask.line[l][n++] = (char)*p++;
    }
    s_ask.lines = l + 1;
    for (int vk = 0; vk < 256; vk++) hold(vk, 0);
    rc_release_keys();
    s_open = 0;
}
int ov_answer(void) {   /* 0 the first button, 1 the second, -1 not yet */
    if (s_ask.answer >= 0) s_ask.on = 0;
    return s_ask.answer;
}
void ov_ask_close(void) { s_ask.on = 0; }
/* a question of the menu: nobody waits for the answer, so it is taken here */
static void ask_then(const char *utf8, void (*then)(int), int arg) {
    char s[200];
    wa_text_from_utf8(s, sizeof s, utf8);
    ov_ask(s, 2, 1);
    s_then = then; s_then_arg = arg;
}
static void ask_done(void) {
    if (!s_then || s_ask.answer < 0) return;
    void (*then)(int) = s_then;
    s_then = NULL; s_ask.on = 0;
    if (s_ask.answer == 0) then(s_then_arg);
    else { s_open = 1; }               /* no: back to the list */
}
static void ask_key(int vk) {
    if (vk == VK_OK) s_ask.answer = s_ask.sel;
    else if (vk == VK_CANCEL) s_ask.answer = s_ask.buttons - 1;
    else if (s_ask.buttons > 1) s_ask.sel ^= 1;
    ask_done();
}
static int ask_button_x(int i) { return s_ask.buttons == 1 ? 270 : 150 + i * 190; }

#ifdef LVNSX
enum { MX = 170, MW = 300, ROW = 32 };
#else
enum { MX = 170, MW = 300, ROW = 34 };
#endif
static int menu_top(int n) { return (SCR_H - n * ROW) / 2; }

static void volume(int id, int by, int round) {
    int *v = &s_vol[id - ID_BGM];
    *v += by;
    if (*v > 10) *v = round ? 0 : 10;
    if (*v < 0) *v = 0;
    audio_port_volume(s_vol[0], s_vol[1]);
    cfg_save();
}
#ifdef LVNSX
static void do_save(int slot) { s_open = 0; if (lv_save(slot)) ov_notice("保存しました"); }
static void do_load(int slot) { s_open = 0; lv_load(slot); }
static void choose_slot(void) {
    int slot = s_sel + 1; char when[40];
    if (slot > LV_SLOTS) { s_sel = s_page == ID_LOAD; s_page = 0; return; }
    int used = lv_slot(slot, when, sizeof when);
    if (s_page == ID_SAVE) {
        if (used) ask_then("このデータに上書きしますか？", do_save, slot);
        else do_save(slot);
    } else if (used) {
        if (lv_playing()) ask_then("読み込みますか？\n今の場面は失われます。", do_load, slot);
        else do_load(slot);
    }
}
#endif

static void choose(void) {
    int it[16], n = items(it);
    if (s_sel >= n) return;
#ifdef LVNSX
    if (s_page) { choose_slot(); return; }
#endif
    int id = k_items[it[s_sel]].id;
    if (id == 1) { s_scale = (s_scale + 1) % 3; rc_apply_video(); cfg_save(); return; }
    if (id == ID_BGM || id == ID_SE) { volume(id, 1, 1); return; }
#ifdef LVNSX
    if (id == ID_SAVE || id == ID_LOAD) {
        if (id == ID_SAVE ? !lv_can_save() : !lv_can_load()) { ov_notice(id == ID_SAVE ? "今は保存できません" : "今は読み込めません"); return; }
        s_page = id; s_sel = 0;
        return;
    }
#endif
    if (id == FONT_ITEM) {
        wa_font_select((wa_font_current() + 1) % wa_font_count());
        cfg_save();
        rc_command(40006);   /* the program makes its font again and repaints */
        return;
    }
    if (id) rc_command(id);
    if (!IS_CHECK(id)) s_open = 0;
}
static void menu_key(int vk) {
    if (s_ask.on) { ask_key(vk); return; }
    int it[16], n = items(it);
    if (vk == VK_UP_) s_sel = (s_sel + n - 1) % n;
    else if (vk == VK_DOWN_) s_sel = (s_sel + 1) % n;
    else if (vk == VK_OK) choose();
    else if (vk == VK_CANCEL && s_page) { s_sel = s_page == ID_LOAD; s_page = 0; }
    else if (vk == VK_CANCEL) s_open = 0;
    else if (!s_page && (vk == VK_LEFT_ || vk == VK_RIGHT_)) {
        int id = k_items[it[s_sel]].id;
        if (id == ID_BGM || id == ID_SE) volume(id, vk == VK_RIGHT_ ? 1 : -1, 0);
    }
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
    if (s_ask.on) return;
    s_open = !s_open;
    s_sel = s_page = 0;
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
    if ((s_ax == 0 && s_ay == 0) || ov_is_open()) return;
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

int ov_vk_of_button(int b) {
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
        int down = e->type == SDL_CONTROLLERBUTTONDOWN, b = e->cbutton.button, vk = ov_vk_of_button(b);
        if (down && (b == SDL_CONTROLLER_BUTTON_START || b == SDL_CONTROLLER_BUTTON_BACK)) toggle_menu();
        else if (vk && ov_is_open()) { if (down) menu_key(vk); }
        else if (vk) hold(vk, down);
        return 1;
    }
    case SDL_CONTROLLERAXISMOTION:
        if (e->caxis.axis == SDL_CONTROLLER_AXIS_LEFTX) s_ax = axis(e->caxis.value);
        else if (e->caxis.axis == SDL_CONTROLLER_AXIS_LEFTY) s_ay = axis(e->caxis.value);
        return 1;
    case SDL_KEYDOWN:
        if (e->key.keysym.sym == SDLK_F1) { if (!e->key.repeat) toggle_menu(); return 1; }
        if (!ov_is_open()) return 0;
        switch (e->key.keysym.sym) {
        case SDLK_LEFT: menu_key(VK_LEFT_); break;
        case SDLK_RIGHT: menu_key(VK_RIGHT_); break;
        case SDLK_UP: menu_key(VK_UP_); break;
        case SDLK_DOWN: menu_key(VK_DOWN_); break;
        case SDLK_RETURN: case SDLK_SPACE: case SDLK_x: menu_key(VK_OK); break;
        case SDLK_BACKSPACE: case SDLK_ESCAPE: case SDLK_z: menu_key(VK_CANCEL); break;
        default: break;
        }
        return 1;
    case SDL_MOUSEBUTTONDOWN:
        s_pointer = 0;
        if (s_ask.on) {
            int x, y, top = ask_top() + s_ask.lines * AROW + 14;
            rc_mouse_at(e->button.x, e->button.y, &x, &y);
            for (int i = 0; i < s_ask.buttons; i++)
                if (x >= ask_button_x(i) - 20 && x < ask_button_x(i) + 140 && y >= top - 10 && y < top + 36) s_ask.answer = i;
            ask_done();
            return 1;
        }
        if (s_open) {
            int x, y, it[16], n = items(it), top = menu_top(n);
            rc_mouse_at(e->button.x, e->button.y, &x, &y);
            if (x < MX || x >= MX + MW || y < top || y >= top + n * ROW) s_open = 0;
            else { s_sel = (y - top) / ROW; choose(); }
            return 1;
        }
        return 0;
    case SDL_MOUSEMOTION:
        s_pointer = 0;
        return ov_is_open();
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
    int it[16], n = items(it), top = menu_top(n);
    if (s_sel >= n) s_sel = n - 1;
    shade(p, MX - 16, top - 8, MW + 32, n * ROW + 16);
    if (s_page) shade(p, MX - 16, top - 8, MW + 32, n * ROW + 16);   /* small letters: darker */
    for (int i = 0; i < n; i++) {
#ifdef LVNSX
        if (s_page) {
            char t[80], when[40];
            uint32_t c = i == s_sel ? 0xffffe060u : 0xffffffffu;
            int used = i < LV_SLOTS && lv_slot(i + 1, when, sizeof when);
            if (i == LV_SLOTS) snprintf(t, sizeof t, "戻る");
            else snprintf(t, sizeof t, "%2d  %s", i + 1, used ? when : "――――");
            if (s_page == ID_LOAD && i < LV_SLOTS && !used) c = i == s_sel ? 0xffa09040u : 0xff909090u;
            print(p, MX, top + i * ROW + 5, c, t);
            continue;
        }
#endif
        int id = k_items[it[i]].id, y = top + i * ROW + 5;
        uint32_t c = i == s_sel ? 0xffffe060u : 0xffffffffu;
        print(p, MX, y, c, k_items[it[i]].name);
        if (id == FONT_ITEM) {   /* the file's name, or the one of the system */
            char t[40]; const char *f = wa_font_name(wa_font_current());
            snprintf(t, sizeof t, "%.18s", *f ? f : "標準");
            print(p, MX + 100, y, c, t);
        }
        const char *v = id == 1 ? scale[s_scale] : IS_CHECK(id) ? rc_menu_checked(id) ? "オン" : "オフ" : NULL;
        char num[8];
        if (id == ID_BGM || id == ID_SE) { snprintf(num, sizeof num, "%d", s_vol[id - ID_BGM] * 10); v = num; }
        if (v) print(p, MX + 210, y, c, v);
    }
}
static void draw_ask(uint32_t *p) {
    int y = ask_top();
    shade(p, AX, y - 14, AW, s_ask.lines * AROW + 74);
    shade(p, AX, y - 14, AW, s_ask.lines * AROW + 74);
    for (int i = 0; i < s_ask.lines; i++)
        wa_text_draw(p, 640, SCR_H, AX + 10, y + i * AROW, s_ask.line[i], 80, 20, 20, 0xffffffffu, 0xff000000u);
    for (int i = 0; i < s_ask.buttons; i++) {
        print(p, ask_button_x(i), y + s_ask.lines * AROW + 14, i == s_ask.sel ? 0xffffe060u : 0xffffffffu, s_ask.name[i]);
        if (i == s_ask.sel) print(p, ask_button_x(i) - 24, y + s_ask.lines * AROW + 14, 0xffffe060u, "＞");
    }
}
static uint8_t s_cur[32 * 32];
static int s_cur_on, s_cur_x, s_cur_y;
void ov_cursor(const unsigned char *pix, int hot_x, int hot_y) { memcpy(s_cur, pix, sizeof s_cur); s_cur_x = hot_x; s_cur_y = hot_y; s_cur_on = 1; }
static void draw_pointer(uint32_t *p) {
    int x0, y0; rc_mouse_get(&x0, &y0);
    if (s_cur_on) {   /* the program's own */
        for (int j = 0; j < 32; j++)
            for (int i = 0; i < 32; i++) {
                int x = x0 - s_cur_x + i, y = y0 - s_cur_y + j, c = s_cur[j * 32 + i];
                if (c && x >= 0 && x < 640 && y >= 0 && y < SCR_H) p[y * 640 + x] = c == 2 ? 0xffffffffu : 0xff000000u;
            }
        return;
    }
    for (int r = 0; r < 20; r++)
        for (int c = 0; c <= r * 2 / 3; c++) {
            int x = x0 + c, y = y0 + r;
            if (x < 0 || x > 639 || y < 0 || y > SCR_H - 1) continue;
            p[y * 640 + x] = (c == 0 || c == r * 2 / 3 || r == 19) ? 0xff000000u : 0xffffffffu;
        }
}
void ov_draw(uint32_t *p) {
    if (s_ask.on) draw_ask(p);
    else if (s_open) draw_menu(p);
    else if (s_pointer) draw_pointer(p);
    if (ov_notice_active()) { shade(p, 0, 0, 640, 30); print(p, 10, 5, 0xffffffffu, s_notice); }
}

int  ov_is_open(void) { return s_open || s_ask.on; }
int  ov_cursor_active(void) { return s_pointer; }
int  ov_scale_mode(void) { return s_scale; }
void ov_notice(const char *m) { fprintf(stderr, "%s\n", m); snprintf(s_notice, sizeof s_notice, "%s", m); s_notice_until = SDL_GetTicks() + 4000; }
int  ov_notice_active(void) { return s_notice[0] && (int32_t)(s_notice_until - SDL_GetTicks()) > 0; }
