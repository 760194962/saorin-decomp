/* The choice between the two programs, shown by saorin-nx.nro before its game, and the way from one to the
 * other.  They stay two programs: on the Switch the loader is told which one comes next (envSetNextLoad)
 * and starts it when this one ends; lvnsx-nx.nro is given the way back with --back. */
#ifdef __SWITCH__
#include <switch.h>
#else
#ifdef _WIN32
#include <process.h>
#else
#include <unistd.h>
#endif
#endif
#include "guest.h"
#include "launcher.h"
#include "overlay.h"
#include "font.h"
#include <SDL.h>
#include <stdlib.h>
#include <string.h>

/* ---- which program comes next ---- */
static char s_next[8][1024];
static int s_nn;
static void next_clear(void) { s_nn = 0; }
static void next_add(const char *a) { if (s_nn < 8) snprintf(s_next[s_nn++], sizeof s_next[0], "%s", a); }
int next_can(void) {
#ifdef __SWITCH__
    return envHasNextLoad();
#else
    return 1;
#endif
}
/* The last thing before the end, with the screen and the sound already given back. */
void next_go(void) {
    if (!s_nn || rc_closing()) return;
    fprintf(stderr, "[next] %s\n", s_next[0]);
#ifdef __SWITCH__
    static char line[4096];
    line[0] = 0;
    for (int i = 0; i < s_nn; i++) {
        size_t n = strlen(line);
        snprintf(line + n, sizeof line - n, "%s\"%s\"", i ? " " : "", s_next[i]);
    }
    envSetNextLoad(s_next[0], line);
#else
    char *a[9]; static char q[8][1030];
    int n = s_nn;
    for (int i = 0; i < n; i++) {
#ifdef _WIN32   /* it joins them into one line */
        snprintf(q[i], sizeof q[i], "\"%s\"", s_next[i]); a[i] = q[i];
#else
        a[i] = s_next[i];
#endif
    }
    (void)q; a[n] = NULL; s_nn = 0;
#ifdef _WIN32
    exit((int)_spawnv(_P_WAIT, s_next[0], (const char *const *)a));
#else
    execv(s_next[0], a);
#endif
#endif
}
void next_back(const char *prog, const char *dir, const char *save) {
    next_clear();
    next_add(prog);
#ifndef __SWITCH__
    next_add("--dir"); next_add(dir); next_add("--save"); next_add(save);
#else
    (void)dir; (void)save;
#endif
}

#ifndef LVNSX
static int there(const char *p) { FILE *f = fopen(p, "rb"); if (f) fclose(f); return f != NULL; }

/* the other program: beside this one, or in the folder of its own it had before */
static int other_program(const char *self, char *out, size_t cap) {
    int d = 0;
    for (int i = 0; self[i]; i++) if (self[i] == '/' || self[i] == '\\') d = i + 1;
#if defined __SWITCH__
    static const char name[] = "lvnsx-nx.nro";
#elif defined _WIN32
    static const char name[] = "lvnsx.exe";
#else
    static const char name[] = "lvnsx";
#endif
    snprintf(out, cap, "%.*s%s%s", d, self, d ? "" : "./", name);
    if (there(out)) return 1;
#ifdef __SWITCH__
    snprintf(out, cap, "sdmc:/switch/saorin-nx/lvnsx-nx.nro");
    if (there(out)) return 1;
    snprintf(out, cap, "sdmc:/switch/lvnsx-nx/lvnsx-nx.nro");
    if (there(out)) return 1;
#endif
    return 0;
}

/* ---- the icon of an exe: the largest of its resources of type 3 ---- */
enum { ICON = 160 };
typedef struct { const uint8_t *d; size_t n; uint32_t rva, raw, best, area; } Pe;
static uint32_t rd(const Pe *p, size_t at, int n) {
    uint32_t v = 0;
    if (at > p->n || p->n - at < (size_t)n) return 0;
    for (int i = 0; i < n; i++) v |= (uint32_t)p->d[at + (size_t)i] << 8 * i;
    return v;
}
static void icon_walk(Pe *p, uint32_t at, int level) {
    uint32_t k = rd(p, p->raw + at + 12, 2) + rd(p, p->raw + at + 14, 2);
    for (uint32_t i = 0; i < k && i < 256; i++) {
        uint32_t id = rd(p, p->raw + at + 16 + 8 * i, 4), to = rd(p, p->raw + at + 20 + 8 * i, 4);
        if (level == 0 && id != 3) continue;
        if (to >> 31) { if (level < 3) icon_walk(p, to & 0x7fffffffu, level + 1); }
        else {
            uint32_t o = rd(p, p->raw + to, 4) - p->rva + p->raw, a = rd(p, o + 4, 4) * rd(p, o + 14, 2);
            if (a > p->area) { p->area = a; p->best = o; }
        }
    }
}
/* ICON x ICON pixels, clear ones 0; 0: there is none that can be read */
static int icon_load(const char *path, uint32_t *out) {
    FILE *f = fopen(path, "rb");
    if (!f) return 0;
    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *d = len > 0 && len < 16 << 20 ? (uint8_t *)malloc((size_t)len) : NULL;
    Pe p = { d, 0, 0, 0, 0, 0 };
    if (d) p.n = fread(d, 1, (size_t)len, f);
    fclose(f);
    uint32_t pe = rd(&p, 60, 4), so = pe + 24 + rd(&p, pe + 20, 2);
    p.rva = rd(&p, pe + 24 + 112, 4);
    for (uint32_t i = 0; i < rd(&p, pe + 6, 2); i++) {
        uint32_t o = so + 40 * i, a = rd(&p, o + 12, 4), n = rd(&p, o + 8, 4), r = rd(&p, o + 16, 4);
        if (p.rva >= a && p.rva - a < (n > r ? n : r)) p.raw = rd(&p, o + 20, 4) + p.rva - a;
    }
    if (p.raw) icon_walk(&p, 0, 0);
    uint32_t o = p.best, w = rd(&p, o + 4, 4), h = rd(&p, o + 8, 4) / 2, bpp = rd(&p, o + 14, 2);
    int ok = o && w && h && w <= 256 && h <= 256 && (bpp == 4 || bpp == 8);
    if (ok) {
        uint32_t used = rd(&p, o + 32, 4), pal = o + 40, xo = pal + 4 * (used ? used : 1u << bpp);
        uint32_t row = (w * bpp + 31) / 32 * 4, an = xo + row * h, arow = (w + 31) / 32 * 4;
        for (uint32_t y = 0; y < ICON; y++)
            for (uint32_t x = 0; x < ICON; x++) {
                uint32_t sx = x * w / ICON, sy = h - 1 - y * h / ICON;
                uint32_t b = rd(&p, xo + sy * row + sx * bpp / 8, 1);
                if (bpp == 4) b = sx & 1 ? b & 15 : b >> 4;
                int clear = rd(&p, an + sy * arow + sx / 8, 1) & 0x80u >> (sx & 7);
                out[y * ICON + x] = clear ? 0 : 0xff000000u | (rd(&p, pal + 4 * b, 4) & 0xffffffu);
            }
    }
    free(d);
    return ok;
}

/* ---- the picture ----
 * As in the other packs (vn-port-design): black, each program its icon in whole multiples with its name under
 * it, the pair in the middle of the screen.  The chosen one is as it is, with a thin white frame; the other is
 * darker.  Nothing else is written.  The name is four dots high for each multiple of the icon (5 times: 20),
 * and begins 12 dots under it. */
enum { TIMES = ICON / 32, FONT = TIMES * 4, IY = (SCR_H - ICON - 12 - FONT) / 2, NAME_Y = IY + ICON + 12, GAP = 100, DIM = 115 };     /* DIM of 256: 45% */
static const int k_x[2] = { (640 - 2 * ICON - GAP) / 2, (640 - 2 * ICON - GAP) / 2 + ICON + GAP };
static const char *const k_name[2] = { "さおりんといっしょ!!", "「痕」－番外編－" };
static uint32_t s_icon[2][ICON * ICON];
static int s_has[2];

static void box(uint32_t *p, int x, int y, int w, int h, uint32_t c) {
    for (int j = y; j < y + h; j++) for (int i = x; i < x + w; i++) p[j * 640 + i] = c;
}
static void text(uint32_t *p, int x, int y, uint32_t c, const char *utf8, int centre) {
    char s[96];
    wa_text_from_utf8(s, sizeof s, utf8);
    if (centre) x -= (int)strlen(s) * FONT / 4;     /* half a cell for each byte, and half of that */
    /* a cell each; the brackets against the letters they hold, wherever the font puts them in their cell */
    for (const unsigned char *q = (const unsigned char *)s; *q; x += q[0] >= 0x80 ? FONT : FONT / 2, q += q[0] >= 0x80 ? 2 : 1) {
        char one[3] = { (char)q[0], q[0] >= 0x80 ? (char)q[1] : 0, 0 };
        unsigned code = q[0] >= 0x80 ? (unsigned)q[0] << 8 | q[1] : q[0];
        WaGlyph g;
        int dx = 0;
        if ((code == 0x8175 || code == 0x8176) && wa_font_glyph((uint16_t)code, FONT, &g) == 0)
            dx = code == 0x8175 ? FONT - 1 - g.ox - g.w : 1 - g.ox;
        wa_text_draw(p, 640, SCR_H, x + dx, y, one, 1, FONT, FONT, c, 0xff000000u);
    }
}
static uint32_t dim(uint32_t c) {
    return 0xff000000u | ((c >> 16 & 255) * DIM >> 8) << 16 | ((c >> 8 & 255) * DIM >> 8) << 8 | ((c & 255) * DIM >> 8);
}
static void draw(uint32_t *p, int sel) {
    box(p, 0, 0, 640, SCR_H, 0xff000000u);
    for (int i = 0; i < 2; i++) {
        int on = i == sel, x = k_x[i];
        if (on) {       /* one dot wide, four away from the icon */
            box(p, x - 5, IY - 5, ICON + 10, 1, 0xffffffffu); box(p, x - 5, IY + ICON + 4, ICON + 10, 1, 0xffffffffu);
            box(p, x - 5, IY - 5, 1, ICON + 10, 0xffffffffu); box(p, x + ICON + 4, IY - 5, 1, ICON + 10, 0xffffffffu);
        }
        if (s_has[i])
            for (int b = 0; b < ICON; b++)
                for (int a = 0; a < ICON; a++) {
                    uint32_t c = s_icon[i][b * ICON + a];
                    if (c) p[(IY + b) * 640 + x + a] = on ? c : dim(c);
                }
        text(p, x + ICON / 2, NAME_Y, on ? 0xffffffffu : dim(0xffffffffu), k_name[i], 1);
    }
}
static int card_at(int x, int y) {
    for (int i = 0; i < 2; i++) if (x >= k_x[i] - 5 && x < k_x[i] + ICON + 5 && y >= IY - 5 && y < NAME_Y + FONT + 8) return i;
    return -1;
}

/* 0: play this program's game; 1: the end (the other program is set to come next, or nothing is) */
int launcher(const char *self, const char *dir, const char *save) {
    char other[1024], p[1100], last[1100];
    static uint32_t pic[640 * SCR_H];
    snprintf(p, sizeof p, "%s/MAXXDATA.PAK", dir);
    if (!there(p)) return 0;
    snprintf(p, sizeof p, "%s/LVNSX.EXE", dir);
    if (!self || !there(p) || !next_can() || !other_program(self, other, sizeof other)) return 0;
    s_has[1] = icon_load(p, s_icon[1]);
    snprintf(p, sizeof p, "%s/SAORIN.EXE", dir);
    s_has[0] = icon_load(p, s_icon[0]);

    int sel = 0, go = -1, tilted = 0, dirty = 1;
    uint32_t shown = 0;
    snprintf(last, sizeof last, "%s/launcher.cfg", save);
    FILE *f = fopen(last, "r");
    if (f) { if (fgetc(f) == '1') sel = 1; fclose(f); }
    while (go < 0) {
        SDL_Event e;
        int was = sel;
        rc_script();
        while (go < 0 && SDL_PollEvent(&e)) {
            int key = 0;                      /* 1 left, 2 right, 3 yes, 4 no */
            switch (e.type) {
            case SDL_QUIT: rc_close(); return 1;
            case SDL_CONTROLLERDEVICEADDED: case SDL_CONTROLLERDEVICEREMOVED: ov_event(&e); break;
            case SDL_KEYDOWN:
                if (e.key.repeat) break;
                switch (e.key.keysym.sym) {
                case SDLK_LEFT: key = 1; break;
                case SDLK_RIGHT: key = 2; break;
                case SDLK_RETURN: case SDLK_SPACE: key = 3; break;
                case SDLK_BACKSPACE: case SDLK_ESCAPE: key = 4; break;
                default: break;
                }
                break;
            case SDL_CONTROLLERBUTTONDOWN:
                switch (ov_vk_of_button(e.cbutton.button)) {
                case 0x25: key = 1; break;
                case 0x27: key = 2; break;
                case 0x0d: key = 3; break;
                case 0x08: key = 4; break;
                default: break;
                }
                break;
            case SDL_CONTROLLERAXISMOTION:
                if (e.caxis.axis != SDL_CONTROLLER_AXIS_LEFTX) break;
                if (e.caxis.value > -12000 && e.caxis.value < 12000) tilted = 0;
                else if (!tilted && (e.caxis.value > 20000 || e.caxis.value < -20000)) { tilted = 1; key = e.caxis.value < 0 ? 1 : 2; }
                break;
            case SDL_MOUSEMOTION: case SDL_MOUSEBUTTONDOWN: {
                int x, y, c, down = e.type == SDL_MOUSEBUTTONDOWN;
                if (down) rc_mouse_at(e.button.x, e.button.y, &x, &y); else rc_mouse_at(e.motion.x, e.motion.y, &x, &y);
                if ((c = card_at(x, y)) >= 0) { sel = c; if (down) key = 3; }
                break;
            }
            default: break;
            }
            if (key == 1) sel = 0;
            else if (key == 2) sel = 1;
            else if (key == 3) go = sel;
            else if (key == 4) { next_clear(); return 1; }
        }
        if (dirty || sel != was || SDL_GetTicks() - shown >= 100) {   /* now and then too: the dock changes the display */
            draw(pic, sel);
            rc_picture(pic);
            dirty = 0; shown = SDL_GetTicks();
        }
        SDL_Delay(5);
    }
    if ((f = fopen(last, "w")) != NULL) { fputc('0' + go, f); fclose(f); }
    memset(pic, 0, sizeof pic);
    rc_picture(pic);
    next_back(self, dir, save);               /* after its end the choice comes again */
    if (go == 0) return 0;
    next_clear();
    next_add(other);
    next_add("--back"); next_add(self);
#ifndef __SWITCH__
    next_add("--dir"); next_add(dir); next_add("--save"); next_add(save);
#endif
    return 1;
}
#endif
