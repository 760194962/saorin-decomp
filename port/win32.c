/* The Windows SAORIN.EXE and LVNSX.EXE run on: every function of api.h, on SDL2.  From the WHITE ALBUM and
 * Leaf Fight 97 ports.
 * What is particular to this program:
 *   - it draws in 256 colours and fades by changing the palette of the screen, so the picture is kept as palette
 *     indices and is recoloured when the palette changes;
 *   - the game runs in a thread of its own beside the window's.  Here it runs inside the window's GetMessage, and
 *     the messages are delivered whenever it looks at the clock or the keys, or sleeps: every loop does one of them.
 * LVNSX.EXE has one thread, which runs the game inside a message sent at the start and takes the messages itself. */
#include "guest.h"
#include "winapi.h"
#include "audio.h"
#include "font.h"
#include "overlay.h"
#ifdef LVNSX
#include "lvnsx_port.h"
#endif
#include "launcher.h"

#include <SDL.h>
#include <ctype.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#ifdef _WIN32
#include <direct.h>
#define rc_mkdir(p) _mkdir(p)
#else
#define rc_mkdir(p) mkdir((p), 0755)
#endif

static const struct { const char *name; int nargs; } k_api[] = {
#define X(n, c) { #n, (c) },
#include "api.h"
#undef X
};

#define ARG(i) RD(esp + 4u + 4u * (uint32_t)(i), 4)

/* ---- memory helpers ---- */
static void mem_get(void *dst, uint32_t a, uint32_t n) {
    uint8_t *d = (uint8_t *)dst;
    for (uint32_t i = 0; i < n; i++) d[i] = (uint8_t)RD(a + i, 1);
}
static void mem_put(uint32_t a, const void *src, uint32_t n) {
    const uint8_t *s = (const uint8_t *)src;
    for (uint32_t i = 0; i < n; i++) WR(a + i, 1, s[i]);
}
static void mem_set(uint32_t a, int v, uint32_t n) { for (uint32_t i = 0; i < n; i++) WR(a + i, 1, (uint32_t)v); }
static void str_get(char *dst, uint32_t a, size_t cap) {
    size_t i = 0;
    if (!a) { dst[0] = 0; return; }
    for (; i + 1 < cap; i++) { char c = (char)RD(a + (uint32_t)i, 1); dst[i] = c; if (!c) return; }
    dst[i] = 0;
}
/* A host pointer for a run of emulated memory that lies in one region. */
static uint8_t *host(uint32_t a, uint32_t n) { return rc_ptr(a, n ? n : 1, 1); }

/* ---- heap ----
 * The block list is kept outside the program's memory, so a buffer the game
 * overruns a little (as Windows' own heap lets it) cannot break the heap; every
 * block also has 16 bytes of slack after it, as a Windows heap block has. */
typedef struct { uint32_t addr, size; int used; } Blk;
static Blk *g_blk;
static int g_nblk, g_capblk;
static uint32_t g_brk = RC_HEAP_VA + 0x10000u;      /* block arena end */
static void blk_insert(int at, Blk b) {
    if (g_nblk == g_capblk) { g_capblk = g_capblk ? g_capblk * 2 : 1024; g_blk = (Blk *)realloc(g_blk, sizeof(Blk) * (size_t)g_capblk); }
    memmove(&g_blk[at + 1], &g_blk[at], sizeof(Blk) * (size_t)(g_nblk - at));
    g_blk[at] = b; g_nblk++;
}
static int blk_find(uint32_t a) {
    int lo = 0, hi = g_nblk - 1;
    while (lo <= hi) { int m = (lo + hi) / 2; if (g_blk[m].addr == a) return m; if (g_blk[m].addr < a) lo = m + 1; else hi = m - 1; }
    return -1;
}
static uint32_t heap_alloc(uint32_t n, int zero) {
    uint32_t need = (n + 16u + 15u) & ~15u;
    for (int i = 0; i < g_nblk; i++) {
        Blk *b = &g_blk[i];
        if (b->used || b->size < need) continue;
        if (b->size - need >= 64u) {
            Blk rest = { b->addr + need, b->size - need, 0 };
            b->size = need;
            blk_insert(i + 1, rest);
            b = &g_blk[i];
        }
        b->used = 1;
        memset(host(b->addr, b->size), 0, b->size);
        (void)zero;
        return b->addr;
    }
    if (g_brk + need >= RC_HEAP_VA + RC_HEAP_SZ) { fprintf(stderr, "[win] heap full (%u bytes)\n", n); return 0; }
    Blk b = { g_brk, need, 1 };
    blk_insert(g_nblk, b);
    g_brk += need;
    memset(host(b.addr, need), 0, need);
    return b.addr;
}
static void heap_free(uint32_t a) {
    int i = blk_find(a);
    if (i < 0 || !g_blk[i].used) return;
    g_blk[i].used = 0;
    if (i + 1 < g_nblk && !g_blk[i + 1].used) {
        g_blk[i].size += g_blk[i + 1].size;
        memmove(&g_blk[i + 1], &g_blk[i + 2], sizeof(Blk) * (size_t)(g_nblk - i - 2)); g_nblk--;
    }
    if (i > 0 && !g_blk[i - 1].used) {
        g_blk[i - 1].size += g_blk[i].size;
        memmove(&g_blk[i], &g_blk[i + 1], sizeof(Blk) * (size_t)(g_nblk - i - 1)); g_nblk--;
        i--;
    }
    if (i == g_nblk - 1 && !g_blk[i].used) { g_brk = g_blk[i].addr; g_nblk--; }
}
static uint32_t heap_size(uint32_t a) { int i = blk_find(a); return i < 0 ? 0 : g_blk[i].size - 16u; }

/* ---- handles ---- */
enum { H_NONE, H_FONT, H_PAL, H_SEM, H_DC, H_MENU, H_HEAP, H_FILE, H_WAVE };
#ifdef LVNSX
static void use_cursor(void);
#endif
typedef struct { int type; int font_h; uint32_t pal[256]; int npal; FILE *fp; char *save_to; } HObj;
#define NH 256
static HObj g_h[NH];
#define H_BASE 0x00c00000u
static uint32_t h_new(int type) {
    for (int i = 1; i < NH; i++) if (g_h[i].type == H_NONE) { memset(&g_h[i], 0, sizeof g_h[i]); g_h[i].type = type; return H_BASE + (uint32_t)i; }
    return 0;
}
static HObj *h_get(uint32_t h, int type) {
    if (h <= H_BASE || h >= H_BASE + NH) return NULL;
    HObj *o = &g_h[h - H_BASE];
    return (o->type == type) ? o : NULL;
}

/* ---- the window ---- */
#define HWND_MAIN 0x00b00001u
#define HMENU_MAIN 0x00b00002u
#define HDC_WIN   0x00b00003u
static SDL_Window *g_win;
static SDL_Renderer *g_ren;
static SDL_Texture *g_tex;
static uint32_t g_fb[640 * SCR_H];
static uint32_t g_shown[640 * SCR_H];   /* what is on the screen: the picture with the port's menus over it */
static uint8_t g_idx[640 * SCR_H];      /* the screen as the 256-colour display holds it */
static uint32_t g_hwpal[256];         /* its palette */
static int g_fb_w = 640, g_fb_h = SCR_H;
static uint32_t g_wndproc;
static int g_client_w = 640, g_client_h = SCR_H;
static int g_adj_w = 8, g_adj_h = 46;   /* window minus client, from GetSystemMetrics below */
static int g_invalid;            /* WM_PAINT pending */
static uint32_t g_dc_pal;        /* palette selected into the window DC */
static uint32_t g_dc_font;
static uint8_t g_keys[256];         /* the keys as they are */
static int g_pointer_used;          /* chosen with the pointer last, not with the arrows; 2: a finger */
static int g_touch;
static uint32_t g_poke_at;          /* the button to poke the card game's other player, not yet asked for */
void rc_poke(void) { g_poke_at = rc_ticks() | 1; }
static uint8_t g_keys_seen[256];    /* and as of the last message taken, which is what GetKeyboardState tells */
static uint32_t g_mouse_lp;      /* last mouse position, as WM_MOUSEMOVE's lParam */
static int g_quit;
static uint32_t g_quit_at;
static char g_title[128] = EXE_NAME;

#define HWND_DLG 0x00b00020u
static int g_dlg_ended, g_lb_n, g_lb_sel;
static uint32_t g_dlg_result;

typedef struct { uint32_t hwnd, msg, wp, lp, time, x, y; } Msg;
#define QN 256
static Msg g_q[QN];
static int g_qh, g_qt;
static void post(uint32_t msg, uint32_t wp, uint32_t lp) {
    int n = (g_qt + 1) % QN;
    if (n == g_qh) return;   /* full: dropped, as Windows does past 10000 */
    Msg *m = &g_q[g_qt];
    m->hwnd = HWND_MAIN; m->msg = msg; m->wp = wp; m->lp = lp; m->time = rc_ticks(); m->x = m->y = 0;
    g_qt = n;
}
static uint32_t send(uint32_t msg, uint32_t wp, uint32_t lp) {
    if (!g_wndproc) return 0;
    uint32_t a[4] = { HWND_MAIN, msg, wp, lp };
    return rc_callback(g_wndproc, 4, a);
}

/* RC_VCLOCK=<ms>: a made-up clock for comparing two builds (testing).  It stands still except that it moves <ms>
 * each time the program looks for a message and there is none, and by the length of its sleeps; so two builds that
 * do the same see the same times, and nothing waits for real.  RC_KEYS goes by it, the sound is mixed by it.
 * RC_VLOG=<file>: "<ms> fb|out <hash>" for every new picture (the program's own; with the port's menu on top),
 * and the sound (audio.c).  RC_VEND=<ms>: the end.
 * RC_VTILES=<file>: for every new picture of the program its time and a hash of each 20x20 square, to compare with
 * the original exe when the two are not in step. */
static uint32_t g_vstep, g_vt = 1000, g_vend;
static FILE *g_vlog;
static void vclock_init(void) {
    static int init;
    if (init) return;
    init = 1;
    const char *e = getenv("RC_VCLOCK");
    if (!e || atoi(e) <= 0) return;
    g_vstep = (uint32_t)atoi(e);
    if ((e = getenv("RC_VEND")) != NULL) g_vend = (uint32_t)strtoul(e, NULL, 10);
    if ((e = getenv("RC_VLOG")) != NULL) g_vlog = fopen(e, "w");
    audio_virtual(g_vlog);
}
uint32_t rc_ticks(void) { vclock_init(); return g_vstep ? g_vt : SDL_GetTicks(); }
static void vclock_move(uint32_t ms) {
    g_vt += ms;
    audio_virtual_advance((int)ms, g_vt);
    if (g_vend && g_vt >= g_vend) { if (g_vlog) fclose(g_vlog); exit(0); }
}
void rc_delay(uint32_t ms) { vclock_init(); if (g_vstep) vclock_move(ms); else SDL_Delay(ms); }
static void vclock_tiles(const uint32_t *pix) {
    static FILE *f; static int init;
    if (!init) { init = 1; const char *e = getenv("RC_VTILES"); if (e) f = fopen(e, "wb"); }
    if (!f) return;
    uint64_t t[SCR_H / 20 * 32 + 1];
    memset(t, 0, sizeof t);
    t[0] = g_vt;
    for (int y = 0; y < SCR_H; y++)
        for (int x = 0; x < 640; x++) {
            uint64_t k = (uint64_t)(y % 20 * 20 + x % 20 + 1) * 0x9e3779b97f4a7c15ull;
            t[1 + y / 20 * 32 + x / 20] += (pix[y * 640 + x] & 0xffffffu) * ((k ^ k >> 29) | 1);
        }
    fwrite(t, sizeof t, 1, f);
}
static void vclock_picture(int which, const uint32_t *pix) {
    static uint64_t last[2];
    if (!g_vlog) return;
    uint64_t h = 1469598103934665603ull;
    for (int i = 0; i < 640 * SCR_H; i++) h = (h ^ (pix[i] & 0xffffffu)) * 1099511628211ull;
    if (h != last[which]) { last[which] = h; if (!which) vclock_tiles(pix); fprintf(g_vlog, "%u %s %016llx\n", g_vt, which ? "out" : "fb", (unsigned long long)h); }
}

/* RC_SHOTS=<dir>: the screen saved every second (or every RC_SHOT_MS) as <dir>/NNNN.bmp (testing) */
static void shots(void) {
    static const char *dir; static int init, n; static uint32_t next, every = 1000;
    if (!init) { init = 1; dir = getenv("RC_SHOTS"); const char *e = getenv("RC_SHOT_MS"); if (e && atoi(e) > 0) every = (uint32_t)atoi(e); }
    if (!dir || rc_ticks() < next) return;
    next = rc_ticks() + every;
    SDL_Surface *sf = SDL_CreateRGBSurfaceWithFormatFrom(g_shown, 640, SCR_H, 32, 640 * 4, SDL_PIXELFORMAT_ARGB8888);
    if (!sf) return;
    char p[1100]; snprintf(p, sizeof p, "%s/%04d.bmp", dir, n++);
    SDL_SaveBMP(sf, p);
    SDL_FreeSurface(sf);
}

/* RC_FAST=n: the game's own clock and sleeps run n times as fast (testing) */
static uint32_t rc_fast(void) {
    static uint32_t n;
    if (!n) { const char *e = getenv("RC_FAST"); n = e && atoi(e) > 1 ? (uint32_t)atoi(e) : 1; }
    return n;
}

/* Switch: the picture is placed by hand (centred, 4:3) from the real output size; SDL's logical
   size gave a shifted, cropped picture there.  Elsewhere SDL's logical size does it. */
#ifdef __SWITCH__
static SDL_Rect g_dst = { 0, 0, 640, SCR_H };
static void layout(void) {
    int ow = 640, oh = SCR_H;
    SDL_GetRendererOutputSize(g_ren, &ow, &oh);
    if (ow < 1 || oh < 1) return;
    int sc = ov_scale_mode();   /* 0 smooth, 1 sharp, 2 integer */
    int w, h;
    if (sc == 2 && ow >= 640 && oh >= SCR_H) { int k = ow / 640 < oh / SCR_H ? ow / 640 : oh / SCR_H; w = 640 * k; h = SCR_H * k; }
    else if (ow * SCR_H >= oh * 640) { h = oh; w = oh * 640 / SCR_H; }
    else { w = ow; h = ow * SCR_H / 640; }
    g_dst.x = (ow - w) / 2; g_dst.y = (oh - h) / 2; g_dst.w = w; g_dst.h = h;
}
static uint32_t to_game(int x, int y) {
    int gx = (x - g_dst.x) * 640 / g_dst.w, gy = (y - g_dst.y) * SCR_H / g_dst.h;
    if (gx < 0) gx = 0;
    if (gx > 639) gx = 639;
    if (gy < 0) gy = 0;
    if (gy > SCR_H - 1) gy = SCR_H - 1;
    return ((uint32_t)gy << 16) | (uint16_t)gx;
}
#define RC_DST (layout(), &g_dst)
#else
#define RC_DST NULL
static uint32_t to_game(int x, int y) { return ((uint32_t)(uint16_t)y << 16) | (uint16_t)x; }
#endif

#ifdef LVNSX
void rc_press(int button, int x, int y) {
    if (x >= 0) { g_mouse_lp = ((uint32_t)y << 16) | (uint32_t)x; post(0x200, 0, g_mouse_lp); }
    post(button == 1 ? 0x201 : 0x204, (uint32_t)button, g_mouse_lp);
    post(button == 1 ? 0x202 : 0x205, 0, g_mouse_lp);
}
#endif
static uint32_t g_fb_hash, g_fb_changed;   /* when the picture last changed (RC_KEYS "s:") */
static int g_dirty;                        /* painted since the last present */
static uint64_t g_shown_at;                /* when the last present came back */
static int g_frozen;
#ifdef LVNSX
void rc_freeze(int on) { g_frozen = on; }
#endif
static void present(void) {
    if (g_frozen) { g_dirty = 1; return; }
    uint32_t h = 2166136261u;
    for (int i = 0; i < 640 * SCR_H; i += 7) h = (h ^ g_fb[i]) * 16777619u;
    if (h != g_fb_hash) { g_fb_hash = h; g_fb_changed = rc_ticks(); }
    g_dirty = 0;
    memcpy(g_shown, g_fb, sizeof g_shown);
    static int luma = -1;   /* RC_LUMA=1: the picture's mean brightness at each repaint, to time fades (testing) */
    if (luma < 0) luma = getenv("RC_LUMA") != NULL;
    if (luma) {
        uint64_t s = 0;
        for (int i = 0; i < 640 * SCR_H; i += 5) { uint32_t c = g_fb[i]; s += ((c >> 16 & 255) * 3 + (c >> 8 & 255) * 6 + (c & 255)) / 10; }
        fprintf(stderr, "[luma] %u %.2f\n", rc_ticks(), (double)s / (640 * SCR_H / 5));
    }
    ov_draw(g_shown);
    if (g_vstep) vclock_picture(1, g_shown);
    shots();
    g_shown_at = SDL_GetPerformanceCounter();
    if (!g_tex) return;
    SDL_UpdateTexture(g_tex, NULL, g_shown, 640 * 4);
    SDL_RenderClear(g_ren);
    SDL_RenderCopy(g_ren, g_tex, NULL, RC_DST);
    SDL_RenderPresent(g_ren);
    g_shown_at = SDL_GetPerformanceCounter();
}

/* The screen gets the newest picture about 60 times a second; the game sets its own pace
 * (screen_show waits 40 ms between paints, the fades a few ms a step). */
static void show(void) {
    if (g_vstep) { vclock_picture(0, g_fb); g_dirty = 1; return; }
    if (SDL_GetPerformanceCounter() - g_shown_at >= SDL_GetPerformanceFrequency() * 15 / 1000) present();
    else g_dirty = 1;
}

/* ---- keys ---- */
static int vk_of(SDL_Keycode k) {
    if (k >= SDLK_a && k <= SDLK_z) return 'A' + (k - SDLK_a);
    if (k >= SDLK_0 && k <= SDLK_9) return '0' + (k - SDLK_0);
    if (k >= SDLK_F1 && k <= SDLK_F12) return 0x70 + (k - SDLK_F1);
    switch (k) {
    case SDLK_RETURN: case SDLK_KP_ENTER: return 0x0d;
    case SDLK_ESCAPE: return 0x1b;   case SDLK_SPACE: return 0x20;
    case SDLK_BACKSPACE: return 0x08; case SDLK_TAB: return 0x09;
    case SDLK_LEFT: return 0x25; case SDLK_UP: return 0x26; case SDLK_RIGHT: return 0x27; case SDLK_DOWN: return 0x28;
    case SDLK_PAGEUP: return 0x21; case SDLK_PAGEDOWN: return 0x22; case SDLK_END: return 0x23; case SDLK_HOME: return 0x24;
    case SDLK_INSERT: return 0x2d; case SDLK_DELETE: return 0x2e;
    case SDLK_LSHIFT: case SDLK_RSHIFT: return 0x10;
    case SDLK_LCTRL: case SDLK_RCTRL: return 0x11;
    case SDLK_LALT: case SDLK_RALT: return 0x12;
    default: return 0;
    }
}

/* ---- sound: waveOut (one stream: the game plays one sound at a time) ---- */
static uint32_t g_wave_hdr;      /* WAVEHDR being played */
static uint32_t g_wave_cb;       /* window that hears MM_WOM_DONE */
static int16_t *g_wave_pcm;
static uint32_t g_wave_rate = 11025;
static void wave_done(void) {
    if (!g_wave_hdr) return;
    uint32_t h = g_wave_hdr;
    g_wave_hdr = 0;
    WR(h + 16, 4, (RD(h + 16, 4) | 1u) & ~0x10u);   /* WHDR_DONE, not WHDR_INQUEUE */
    if (g_wave_cb) post(0x3bd, H_BASE, h);           /* MM_WOM_DONE */
}
static void wave_poll(void) {
    if (g_wave_hdr && audio_se_remaining_ms() == 0) wave_done();
}

/* ---- CD audio through MCI ---- */
static int g_cd_tf = 0;          /* time format: 0 ms, 2 MSF, 10 TMSF */
static int g_cd_track = -1;      /* playing */
static int g_cd_ntracks;
static uint32_t g_cd_play_t0;
static int cd_len_ms(int t) { int ms = audio_track_length_ms(t); return ms < 0 ? 0 : ms; }
static uint32_t msf(int ms) { int f = ms * 75 / 1000; return (uint32_t)(f / 75 / 60) | (uint32_t)((f / 75) % 60) << 8 | (uint32_t)(f % 75) << 16; }

static uint32_t mci(uint32_t dev, uint32_t msg, uint32_t flags, uint32_t parms) {
    switch (msg) {
    case 0x803:   /* MCI_OPEN */
        if (parms) WR(parms + 4, 4, 1);
        if (!g_cd_ntracks) { g_cd_ntracks = 1; for (int t = 2; t < 99 && audio_has_track(t); t++) g_cd_ntracks = t; }
        return 0;
    case 0x804: case 0x808: case 0x809:   /* CLOSE, STOP, PAUSE */
        audio_music_stop(); g_cd_track = -1; return 0;
    case 0x80d:   /* MCI_SET */
        if (flags & 0x400) g_cd_tf = (int)RD(parms + 4, 4);
        return 0;
    case 0x806: { /* MCI_PLAY: from track (TMSF) to the next */
        uint32_t from = (flags & 4) ? RD(parms + 4, 4) : 0;
        int t = (g_cd_tf == 10) ? (int)(from & 0xff) : 2;
        if (getenv("RC_TRACE")) fprintf(stderr, "[cd] play track %d (flags %x, from %x, to %x, format %d) at %u ms\n", t, flags, from, (flags & 8) ? RD(parms + 8, 4) : 0, g_cd_tf, rc_ticks());
        if (audio_music_play(t, 0) != 0) { g_cd_track = -1; return 0; }
        g_cd_track = t; g_cd_play_t0 = rc_ticks();
        return 0;
    }
    case 0x814: { /* MCI_STATUS */
        uint32_t item = RD(parms + 8, 4), ret = 0;
        switch (item) {
        case 1: /* LENGTH */
            if (flags & 0x10) ret = msf(cd_len_ms((int)RD(parms + 12, 4)));
            else { int s = 0; for (int t = 1; t <= g_cd_ntracks; t++) s += cd_len_ms(t); ret = msf(s); }
            break;
        case 2: /* POSITION */
            if (flags & 0x10) ret = (uint32_t)RD(parms + 12, 4);   /* track start (TMSF: the track) */
            else if (g_cd_track > 0) { int p = audio_music_pos_ms(); ret = (uint32_t)g_cd_track | msf(p < 0 ? 0 : p) << 8; }
            break;
        case 3: ret = (uint32_t)g_cd_ntracks; break;                   /* NUMBER_OF_TRACKS */
        case 4: ret = (g_cd_track > 0 && audio_music_pos_ms() >= 0) ? 0x20eu : 0x20du; break;   /* MODE play/stop */
        case 5: ret = 1; break;                                       /* MEDIA_PRESENT */
        case 6: ret = (uint32_t)g_cd_tf; break;
        case 7: ret = 1; break;                                       /* READY */
        case 8: ret = (uint32_t)(g_cd_track > 0 ? g_cd_track : 1); break;
        default: ret = 0; break;
        }
        WR(parms + 4, 4, ret);
        return 0;
    }
    default:
        return 0;
    }
    (void)dev;
}

/* ---- files: the game directory, read-only; written files go to the save directory ---- */
static char g_game_dir[1024], g_save_dir[1024];
#define FAKE_DIR "C:\\LEAF\\"
static const char *base_name(const char *p) {
    if (strncmp(p, FAKE_DIR, sizeof(FAKE_DIR) - 1) == 0) return p + sizeof(FAKE_DIR) - 1;
    if (p[0] && p[1] == ':') p += 2;
    while (*p == '\\' || *p == '/') p++;
    return p;
}
/* case-insensitive path below dir; the part found goes to out */
static int find_ci(const char *dir, const char *rel, char *out, size_t cap) {
    char cur[1300], part[260];
    snprintf(cur, sizeof cur, "%s", dir);
    while (*rel) {
        size_t k = 0;
        while (*rel && *rel != '\\' && *rel != '/' && k + 1 < sizeof part) part[k++] = *rel++;
        part[k] = 0;
        while (*rel == '\\' || *rel == '/') rel++;
        char next[1300];
        snprintf(next, sizeof next, "%s/%s", cur, part);
        struct stat st;
        if (stat(next, &st) != 0) {
            DIR *d = opendir(cur);
            int ok = 0;
            if (d) {
                struct dirent *e;
                while ((e = readdir(d)) != NULL)
                    if (strcasecmp(e->d_name, part) == 0) { snprintf(next, sizeof next, "%s/%s", cur, e->d_name); ok = 1; break; }
                closedir(d);
            }
            if (!ok) { snprintf(out, cap, "%s", next); return -1; }
        }
        snprintf(cur, sizeof cur, "%s", next);
    }
    snprintf(out, cap, "%s", cur);
    return 0;
}
/* A file written whole goes to <path>.tmp first and takes the old one's place only when all of
 * it is on the disk, so a full card or a power cut in between leaves the old save as it was.
 * <path>.new is a finished file on its way there: the Switch cannot rename over an existing
 * file, so the old one is removed first, and rc_save_recover puts a stranded one in place. */
#define SAVE_TMP ".tmp"
#define SAVE_NEW ".new"
static int save_place(const char *from, const char *to) {
    if (rename(from, to) == 0) return 0;
    remove(to);
    return rename(from, to);
}
FILE *rc_save_open(const char *path, const char *mode) {
    char t[1400]; snprintf(t, sizeof t, "%s" SAVE_TMP, path);
    FILE *f = fopen(t, mode);
    if (!f) { fprintf(stderr, "[win] cannot write %s\n", t); ov_notice(SAVE_FAILED); }
    return f;
}
int rc_save_close(FILE *f, const char *path) {
    char t[1400], n[1400];
    snprintf(t, sizeof t, "%s" SAVE_TMP, path);
    snprintf(n, sizeof n, "%s" SAVE_NEW, path);
    int bad = ferror(f) != 0;
    if (fclose(f) != 0) bad = 1;
    if (bad) remove(t);
    else bad = save_place(t, n) != 0 || save_place(n, path) != 0;
    if (bad) { fprintf(stderr, "[win] writing %s failed\n", path); ov_notice(SAVE_FAILED); }
    return bad ? -1 : 0;
}
static void rc_save_recover(void) {
    char names[32][260];
    int n = 0;
    DIR *d = opendir(g_save_dir);
    if (!d) return;
    struct dirent *e;
    while (n < 32 && (e = readdir(d)) != NULL) {
        size_t l = strlen(e->d_name), s = sizeof(SAVE_NEW) - 1;
        if (l > s && l < sizeof names[0] && !strcmp(e->d_name + l - s, SAVE_NEW)) strcpy(names[n++], e->d_name);
    }
    closedir(d);
    for (int i = 0; i < n; i++) {
        char from[1300], to[1300];
        snprintf(from, sizeof from, "%s/%s", g_save_dir, names[i]);
        snprintf(to, sizeof to, "%.*s", (int)(strlen(from) - (sizeof(SAVE_NEW) - 1)), from);
        fprintf(stderr, "[win] finishing an interrupted save: %s\n", to);
        save_place(from, to);
    }
}

/* save_to: set to the path a file written whole is to have (rc_save_close), else NULL */
static FILE *open_game_file(const char *name, int write, int create, char **save_to) {
    char p[1300];
    *save_to = NULL;
    const char *rel = base_name(name);
    if (write || create) {
        rc_mkdir(g_save_dir);
        find_ci(g_save_dir, rel, p, sizeof p);
        if (create) {
            for (int k = 1; k < NH; k++)      /* file_ask creates the file and leaves it open; then it is created again */
                if (g_h[k].type == H_FILE && g_h[k].save_to && !strcmp(g_h[k].save_to, p)) {
                    fclose(g_h[k].fp); free(g_h[k].save_to); g_h[k].save_to = NULL; g_h[k].type = H_NONE;
                }
            FILE *f = rc_save_open(p, "w+b");
            if (f && !(*save_to = strdup(p))) { fclose(f); f = NULL; }
            return f;
        }
        FILE *f = fopen(p, "r+b");
        if (f) return f;
        char src[1300];
        if (find_ci(g_game_dir, rel, src, sizeof src) == 0) {   /* first write: copy it over */
            FILE *in = fopen(src, "rb"), *out = fopen(p, "w+b");
            if (in && out) { char buf[8192]; size_t n; while ((n = fread(buf, 1, sizeof buf, in)) > 0) fwrite(buf, 1, n, out); }
            if (in) fclose(in);
            if (out) { fseek(out, 0, SEEK_SET); return out; }
        }
        return NULL;
    }
    if (find_ci(g_save_dir, rel, p, sizeof p) == 0) { FILE *f = fopen(p, "rb"); if (f) return f; }
    if (find_ci(g_game_dir, rel, p, sizeof p) == 0) return fopen(p, "rb");
    return NULL;
}

/* ---- GDI: DIB to the window ---- */
/* The palette of the display changed: what is on it changes colour at once. */
static void recolour(void) {
    for (int i = 0; i < 640 * SCR_H; i++) g_fb[i] = g_hwpal[g_idx[i]];
    show();
}

/* bmi: BITMAPINFOHEADER + 256 WORD (DIB_PAL_COLORS, the only kind this program uses); draws src rect
 * (sx, sy, sw, sh, in DIB coordinates, y up from the bottom) to dst rect */
static void blit_dib(int dx, int dy, int dw, int dh, int sx, int sy, int sw, int sh, uint32_t bits, uint32_t bmi) {
    int32_t w = (int32_t)RD(bmi + 4, 4), h = (int32_t)RD(bmi + 8, 4);
    if (RD(bmi + 14, 2) != 8 || w <= 0 || h <= 0 || dw <= 0 || dh <= 0 || sw <= 0 || sh <= 0) return;
    uint8_t lut[256];
    for (int i = 0; i < 256; i++) lut[i] = (uint8_t)RD(bmi + 40 + 2u * (uint32_t)i, 2);
    int stride = (w + 3) & ~3;
    const uint8_t *px = host(bits, (uint32_t)(stride * h));
    for (int y = 0; y < dh; y++) {
        int ty = dy + y, row = sy + (sh - 1) - (y * sh / dh);     /* sy counts from the bottom */
        if (ty < 0 || ty >= g_fb_h || row < 0 || row >= h) continue;
        const uint8_t *r = px + (size_t)row * (size_t)stride;
        for (int x = 0; x < dw; x++) {
            int tx = dx + x, sxx = sx + x * sw / dw;
            if (tx < 0 || tx >= g_fb_w || sxx < 0 || sxx >= w) continue;
            uint8_t c = lut[r[sxx]];
            g_idx[ty * 640 + tx] = c;
            g_fb[ty * 640 + tx] = g_hwpal[c];
        }
    }
    show();
}

/* ---- events ---- */
/* RC_KEYS="ms:vk,ms:vk,...": keys pressed at those times and held 150 ms, as a
 * player's finger would (testing) */
static void script_keys(void) {
    static const char *p; static int init, held; static uint32_t up_at, click_at, last_key, key_up_at;
    static int key_up_sc = -1;
    if (!init) { init = 1; p = getenv("RC_KEYS"); }
    if (key_up_sc >= 0 && rc_ticks() >= key_up_at) {
        SDL_Event ev; memset(&ev, 0, sizeof ev);
        ev.type = SDL_KEYUP; ev.key.state = SDL_RELEASED; ev.key.keysym.scancode = (SDL_Scancode)key_up_sc;
        ev.key.keysym.sym = SDL_GetKeyFromScancode((SDL_Scancode)key_up_sc);
        SDL_PushEvent(&ev);
        key_up_sc = -1;
    }
    if (key_up_sc >= 0) return;
    if (held && rc_ticks() >= up_at) {
        g_keys[held] &= 1;
        if (held == 1) post(0x202, 0, 0); else post(0x101, (uint32_t)held, 0xc0000001u);
        held = 0;
    }
    if (!p || !*p) {   /* RC_CTL=<file>: more of the same, a line at a time, as they are added to the file */
        static FILE *ctl; static long at; static char line[256];
        const char *name = getenv("RC_CTL");
        if (name && !ctl) ctl = fopen(name, "r");
        if (ctl) {
            fseek(ctl, at, SEEK_SET);
            if (fgets(line, sizeof line, ctl) && strchr(line, '\n')) { at = ftell(ctl); *strchr(line, '\n') = 0; p = line; }
        }
    }
    while (p && *p && !held) {
        unsigned ms = 0, vk = 0, mx = 0, my = 0, hold;
        if (p[0] == 's' && p[1] == ':') {   /* "s:vk": once the picture has been still 600 ms */
            if (sscanf(p + 2, "%x", &vk) != 1 || vk > 0xff) { p = NULL; break; }
            if (rc_ticks() - g_fb_changed < 600 || rc_ticks() - last_key < 700) break;
            hold = 400;
            goto press;
        }
        unsigned sc = 0, khold = 150;
        int rk = *p == '+';
        if (sscanf(p + rk, "%u:k:%u:%u", &ms, &sc, &khold) >= 2) {   /* a real key (SDL scancode), through the menus */
            if (rc_ticks() < (rk ? last_key + ms : ms)) break;
            SDL_Event ev; memset(&ev, 0, sizeof ev);
            ev.type = SDL_KEYDOWN; ev.key.state = SDL_PRESSED; ev.key.keysym.scancode = (SDL_Scancode)sc;
            ev.key.keysym.sym = SDL_GetKeyFromScancode((SDL_Scancode)sc);
            SDL_PushEvent(&ev);
            key_up_sc = (int)sc; key_up_at = rc_ticks() + khold; last_key = rc_ticks();
            p = strchr(p, ',');
            if (p) p++;
            break;
        }
        int ax = 0, ay = 0;
        if (sscanf(p, "%u:a:%d:%d", &ms, &ax, &ay) == 3) {   /* the left stick to (x, y), -100..100 */
            if (rc_ticks() < ms) break;
            SDL_Event ev; memset(&ev, 0, sizeof ev);
            ev.type = SDL_CONTROLLERAXISMOTION; ev.caxis.axis = SDL_CONTROLLER_AXIS_LEFTX; ev.caxis.value = (Sint16)(ax * 327);
            SDL_PushEvent(&ev);
            ev.caxis.axis = SDL_CONTROLLER_AXIS_LEFTY; ev.caxis.value = (Sint16)(ay * 327);
            SDL_PushEvent(&ev);
            p = strchr(p, ',');
            if (p) p++;
            continue;
        }
        if (sscanf(p, "%u:v:%u:%u", &ms, &mx, &my) == 3) {   /* the mouse to (x, y) */
            if (rc_ticks() < ms) break;
            post(0x200, 0, (my << 16) | mx);
            p = strchr(p, ',');
            if (p) p++;
            continue;
        }
        if (sscanf(p, "%u:b:%u:%u", &ms, &mx, &my) == 3) {   /* the controller's button (SDL's number as on a PC; 100, 101: ZL, ZR) down or up */
            if (rc_ticks() < ms) break;
            SDL_Event ev; memset(&ev, 0, sizeof ev);
            if (mx >= 100) { ev.type = SDL_CONTROLLERAXISMOTION; ev.caxis.axis = (Uint8)(SDL_CONTROLLER_AXIS_TRIGGERLEFT + (int)mx - 100); ev.caxis.value = my ? 32767 : 0; }
            else { ev.type = my ? SDL_CONTROLLERBUTTONDOWN : SDL_CONTROLLERBUTTONUP; ev.cbutton.button = (Uint8)mx; }
            SDL_PushEvent(&ev);
            p = strchr(p, ',');
            if (p) p++;
            continue;
        }
#ifdef LVNSX
        unsigned ca = 0, c0 = 0, c1 = 0;   /* "ms:c:address:a:b" calls a function of the program, "ms:w:address:n" writes a byte (hex) */
        if ((sscanf(p, "%u:c:%x:%x:%x", &ms, &ca, &c0, &c1) >= 2 || sscanf(p, "%u:w:%x:%x", &ms, &ca, &c0) == 3) && ca >= 0x401000u) {
            if (rc_ticks() < ms) break;
            static int inside;                /* one call at a time; keys go on meanwhile */
            int call = strchr(p, ':')[1] == 'c';
            if (call && inside) break;
            p = strchr(p, ',');
            if (p) p++;
            if (!call) { WR(ca, 1, c0); continue; }
            fprintf(stderr, "[call] %x %x %x at %u\n", ca, c0, c1, rc_ticks());
            inside = 1; lv_call(ca, c0, c1); inside = 0;
            fprintf(stderr, "[call] %x back at %u\n", ca, rc_ticks());
            break;
        }
#endif
        char tr = 0;
        if (sscanf(p, "%u:%c:%u:%u", &ms, &tr, &mx, &my) == 4 && (tr == 't' || tr == 'r')) {   /* a real click (r: the right button) at (x, y) of the window, through the menus */
            if (rc_ticks() < ms) break;
            SDL_Event ev; memset(&ev, 0, sizeof ev);
            ev.type = SDL_MOUSEBUTTONDOWN; ev.button.button = tr == 'r' ? SDL_BUTTON_RIGHT : SDL_BUTTON_LEFT; ev.button.x = (int)mx; ev.button.y = (int)my;
            SDL_PushEvent(&ev);
            ev.type = SDL_MOUSEBUTTONUP;
            SDL_PushEvent(&ev);
            p = strchr(p, ',');
            if (p) p++;
            continue;
        }
        if (sscanf(p, "%u:m:%u:%u", &ms, &mx, &my) == 3) {   /* the mouse to (x, y), a left click 300 ms later */
            if (rc_ticks() < ms) break;
            uint32_t lp = (my << 16) | mx;
            if (!click_at) { post(0x200, 0, lp); click_at = rc_ticks() + 300; break; }
            if (rc_ticks() < click_at) break;
            click_at = 0;
            g_keys[1] = 0x80; post(0x201, 1, lp);
            held = 1; up_at = rc_ticks() + 150;
            p = strchr(p, ',');
            if (p) p++;
            continue;
        }
        unsigned hl = 150;   /* "ms:vk" or "ms:vk:hold_ms" */
        int rel = *p == '+';   /* "+ms:vk": ms after the previous key went down */
        int nf = sscanf(p + rel, "%u:%x:%u", &ms, &vk, &hl);
        if (nf < 2 || vk > 0xff) { p = NULL; break; }
        if (rc_ticks() < (rel ? last_key + ms : ms)) break;
        hold = hl;
    press:
        held = (int)vk; up_at = rc_ticks() + hold; last_key = rc_ticks();
        g_keys[vk] = (uint8_t)(0x80 | ((g_keys[vk] & 1) ^ 1));
        post(0x100, vk, 1u);
        p = strchr(p, ',');
        if (p) p++;
    }
}

static uint32_t g_timer_ms, g_timer_at;
static void pump(void) {
    SDL_Event e;
    ov_tick();
#ifdef LVNSX
    lv_poll();
    play_tick();
#endif
    if (g_quit && rc_ticks() - g_quit_at > 3000) {   /* some loops (the manual's) do not look whether the program is to end */
        audio_quit();
        rc_win32_quit();
        next_go();
        exit(0);
    }
    script_keys();
    shots();
    int was_open = ov_is_open();
    while (SDL_PollEvent(&e)) {
        if (ov_event(&e)) continue;
        switch (e.type) {
        case SDL_QUIT: post(0x10, 0, 0); if (!g_quit) { g_quit = 1; g_quit_at = rc_ticks(); } break;   /* WM_CLOSE */
        case SDL_KEYDOWN: case SDL_KEYUP: {
            int vk = vk_of(e.key.keysym.sym);
            if (!vk) break;
            int down = e.type == SDL_KEYDOWN;
            if (down) g_keys[vk] = (uint8_t)(0x80 | ((g_keys[vk] & 1) ^ (e.key.repeat ? 0 : 1)));
            else g_keys[vk] &= 1;
            uint32_t lp = 1u | ((uint32_t)e.key.keysym.scancode << 16) | (down ? (e.key.repeat ? 0x40000000u : 0u) : 0xc0000000u);
            post(vk == 0x12 ? (down ? 0x104u : 0x105u) : (down ? 0x100u : 0x101u), (uint32_t)vk, lp);
            break;
        }
        case SDL_MOUSEMOTION: {
            g_touch = e.motion.which == SDL_TOUCH_MOUSEID;
            uint32_t mk = (g_keys[1] & 0x80 ? 1u : 0u) | (g_keys[2] & 0x80 ? 2u : 0u);
            g_mouse_lp = to_game(e.motion.x, e.motion.y);
            post(0x200, mk, g_mouse_lp);
            break;
        }
        case SDL_MOUSEBUTTONDOWN: case SDL_MOUSEBUTTONUP: {
            int down = e.type == SDL_MOUSEBUTTONDOWN;
            g_touch = e.button.which == SDL_TOUCH_MOUSEID;
            int b = e.button.button == SDL_BUTTON_LEFT ? 1 : e.button.button == SDL_BUTTON_RIGHT ? 2 : 0;
            if (!b) break;
            g_keys[b] = down ? 0x80 : 0;
            uint32_t mk = (g_keys[1] & 0x80 ? 1u : 0u) | (g_keys[2] & 0x80 ? 2u : 0u);
            uint32_t lp = to_game(e.button.x, e.button.y);
            post(b == 1 ? (down ? 0x201u : 0x202u) : (down ? 0x204u : 0x205u), mk, lp);
            break;
        }
        case SDL_WINDOWEVENT:
            if (e.window.event == SDL_WINDOWEVENT_EXPOSED) g_invalid = 1;
            break;
        default: break;
        }
    }
    if (was_open != ov_is_open()) present();   /* the menu opened or closed: show it now */
    else if (ov_is_open() || ov_cursor_active() || ov_notice_active()) {   /* the game may not repaint while it waits */
        static uint32_t last;
        if (rc_ticks() - last >= 50) { last = rc_ticks(); present(); }
    }
    if (g_vstep) { if (g_dirty) present(); }
    else if (g_dirty) show();
    /* A waiting game paints nothing, but the display can lose the picture meanwhile (the Switch put
       in its dock gets a new, black one), so it is sent again now and then */
    else if (SDL_GetPerformanceCounter() - g_shown_at >= SDL_GetPerformanceFrequency() / 10) present();
    wave_poll();
    if (g_timer_ms && (int32_t)(rc_ticks() - g_timer_at) >= 0) { g_timer_at = rc_ticks() + g_timer_ms; post(0x113, 1, 0); }
}
static int take(uint32_t m, int remove) {
    if (g_qh == g_qt) {
        if (!g_invalid) return 0;
        Msg p = { HWND_MAIN, 0x0f, 0, 0, rc_ticks(), 0, 0 };   /* WM_PAINT */
        mem_put(m, &p, 28);
        return 1;
    }
    const Msg *q = &g_q[g_qh];
    mem_put(m, q, 28);
    if (remove) {
        uint8_t *k = g_keys_seen;
        if (q->msg == 0x100 || q->msg == 0x104) k[q->wp & 255] = (uint8_t)(0x80 | ((k[q->wp & 255] & 1) ^ 1));
        else if (q->msg == 0x101 || q->msg == 0x105) k[q->wp & 255] &= 1;
        else if (q->msg >= 0x201 && q->msg <= 0x205) k[q->msg < 0x204 ? 1 : 2] = q->msg == 0x201 || q->msg == 0x204 ? 0x80 : 0;
        if (q->msg == 0x100 && q->wp >= 0x25 && q->wp <= 0x28) g_pointer_used = 0;
        else if (q->msg >= 0x200 && q->msg <= 0x205) g_pointer_used = 1 + g_touch;
        g_qh = (g_qh + 1) % QN;
    }
    return 1;
}

/* ---- the game's thread, the timer, the messages ---- */
static uint32_t g_thread_fn, g_thread_arg;

static uint32_t dispatch(uint32_t m) {
    uint32_t a[4] = { RD(m, 4), RD(m + 4, 4), RD(m + 8, 4), RD(m + 12, 4) };
    if (a[1] == 0x0f && !g_invalid) return 0;   /* painted meanwhile */
    return rc_callback(g_wndproc, 4, a);
}

/* What the window's thread would have done meanwhile: called where the game looks at the clock or sleeps. */
static void run_messages(void) {
    static int inside;
    if (inside) return;
    inside = 1;
    pump();
    uint32_t keep = eax, m = (esp -= 28);
    while (take(m, 1)) {
        if (RD(m + 4, 4) == 0x12) { post(0x12, RD(m + 8, 4), 0); break; }   /* WM_QUIT is for GetMessage */
        dispatch(m);
    }
    esp += 28;
    eax = keep;
    inside = 0;
}

/* The game's loops wait by asking for the time or the keys over and over: the messages go out once a ms,
 * and the processor rests when nothing else happens. */
static void turn(void) {
#ifndef LVNSX
    vclock_init();
    if (g_vstep) { vclock_move(g_vstep); run_messages(); return; }
    static uint32_t last, asked;
    uint32_t now = rc_ticks();
    if (now != last) { last = now; asked = 0; run_messages(); }
    else if (++asked > 20) { asked = 0; rc_delay(1); }
#endif
}

#ifdef LVNSX
int  rc_menu(void) { return 101; }
#else
/* ---- the menu bar ---- */
static int g_menu = 101;                                      /* 101 the program, 102 the card game, 103 the race */
static uint8_t g_menu_checked[16] = { [4] = 1, [5] = 1 };    /* 40004 sound effects, 40005 music, 40007 points */
int  rc_menu(void) { return g_menu; }
int  rc_menu_checked(int id) { return id >= 40000 && id < 40016 && g_menu_checked[id - 40000]; }
void rc_command(int id) { post(0x111, (uint32_t)id, 0); }
#endif

/* ---- the shims ---- */
static void ret(int i, uint32_t v) { eax = v; esp += 4u + 4u * (uint32_t)k_api[i].nargs; }

void x86_api(int i) {
    uint32_t r = 0;
    static int trace = -1;
    if (trace < 0) trace = getenv("RC_TRACE") != NULL;
    if (trace) fprintf(stderr, "[api] %s(%x, %x, %x, %x)\n", k_api[i].name, ARG(0), ARG(1), ARG(2), ARG(3));
    switch (i) {
    case API_GlobalAlloc: r = heap_alloc(ARG(1), (ARG(0) & 0x40u) != 0); break;   /* the handle is the pointer */
    case API_GlobalReAlloc: {
        uint32_t old = ARG(0), n = ARG(1), os = heap_size(old);
        uint32_t nw = heap_alloc(n, 1);
        if (nw && old) { uint32_t k = os < n ? os : n; memmove(host(nw, k), host(old, k), k); heap_free(old); }
        r = nw; break;
    }
    case API_GlobalLock: r = ARG(0); break;
    case API_GlobalUnlock: r = 0; break;
    case API_GlobalFree: heap_free(ARG(0)); r = 0; break;
    case API_lstrlenA: { uint32_t a = ARG(0), n = 0; if (a) while (RD(a + n, 1)) n++; r = n; break; }
    /* time */
    case API_GetTickCount: turn(); r = rc_ticks() * rc_fast(); break;
    case API_Sleep: rc_delay(ARG(0) / rc_fast()); run_messages(); break;
    case API_GetSystemTime: {   /* seeds the random numbers, and is the date the greetings go by */
        time_t t = time(NULL);
        t += t - mktime(gmtime(&t)) - 9 * 3600;   /* the game adds Japan's 9 hours: it is to show the time here */
        struct tm *u = gmtime(&t);
        uint16_t st[8] = { (uint16_t)(u->tm_year + 1900), (uint16_t)(u->tm_mon + 1), (uint16_t)u->tm_wday, (uint16_t)u->tm_mday,
                           (uint16_t)u->tm_hour, (uint16_t)u->tm_min, (uint16_t)u->tm_sec, (uint16_t)(rc_ticks() % 1000) };
        if (getenv("RC_FIXED_TIME")) {   /* tests: makes a run repeatable */
            uint16_t f[8] = { 1997, 1, 1, 6, 12, 0, 0, 0 };
            memcpy(st, f, sizeof st);
        }
        mem_put(ARG(0), st, 16); break;
    }
    case API_CreateThread: g_thread_fn = ARG(2); g_thread_arg = ARG(3); if (ARG(5)) WR(ARG(5), 4, 1); r = 0x00b00030u; break;   /* begins in GetMessage */
    case API_SetTimer: g_timer_ms = ARG(2); g_timer_at = rc_ticks() + g_timer_ms; r = ARG(1); break;
    case API_KillTimer: g_timer_ms = 0; r = 1; break;
    case API_CreateSemaphoreA: r = h_new(H_SEM); break;
    case API_WaitForSingleObject: turn(); r = 0; break;   /* never taken; input_get does nothing else in some loops */
    case API_ReleaseSemaphore: if (ARG(2)) WR(ARG(2), 4, 0); r = 1; break;
    /* files */
    case API_OpenFile: {
        char name[260]; str_get(name, ARG(0), sizeof name);
        uint32_t st = ARG(2);
        if (trace) fprintf(stderr, "[api]   OpenFile \"%s\" style %x\n", name, st);
        FILE *f = NULL; char *save_to = NULL;
        if (st & 0x4000u) {   /* OF_EXIST */
            f = open_game_file(name, 0, 0, &save_to);
            if (f) { fclose(f); r = 1; } else r = 0xffffffffu;
            break;
        }
        f = open_game_file(name, (st & 3u) != 0, (st & 0x1000u) != 0, &save_to);
        if (!f) { r = 0xffffffffu; break; }
        uint32_t h = h_new(H_FILE);
        g_h[h - H_BASE].fp = f;
        g_h[h - H_BASE].save_to = save_to;
        r = h; break;
    }
    case API__lread: {
        HObj *o = h_get(ARG(0), H_FILE);
        if (!o) { r = 0xffffffffu; break; }
        uint32_t n = ARG(2), dst = ARG(1), got = 0;
        uint8_t buf[16384];
        while (got < n) {
            size_t k = fread(buf, 1, (n - got) < sizeof buf ? (n - got) : sizeof buf, o->fp);
            if (!k) break;
            mem_put(dst + got, buf, (uint32_t)k); got += (uint32_t)k;
        }
        r = got; break;
    }
    case API__lwrite: {
        HObj *o = h_get(ARG(0), H_FILE);
        if (!o) { r = 0xffffffffu; break; }
        uint32_t n = ARG(2), src = ARG(1);
        uint32_t k = 0;
        while (k < n && fputc((int)RD(src + k, 1), o->fp) != EOF) k++;
        r = k; break;   /* the exe does not look at it: rc_save_close tells the player */
    }
    case API__llseek: {
        HObj *o = h_get(ARG(0), H_FILE);
        if (!o) { r = 0xffffffffu; break; }
        fseek(o->fp, (long)(int32_t)ARG(1), ARG(2) == 0 ? SEEK_SET : ARG(2) == 1 ? SEEK_CUR : SEEK_END);
        r = (uint32_t)ftell(o->fp); break;
    }
    case API__lclose: {
        HObj *o = h_get(ARG(0), H_FILE);
        if (o) {
            if (o->save_to) { rc_save_close(o->fp, o->save_to); free(o->save_to); o->save_to = NULL; }
            else fclose(o->fp);
            o->type = H_NONE;
        }
        r = 0; break;
    }
    /* registry */
    case API_GetDeviceCaps:
        switch (ARG(1)) {
        case 8: r = 640; break; case 10: r = SCR_H; break;    /* HORZRES, VERTRES */
        case 12: r = 8; break; case 14: r = 1; break;       /* BITSPIXEL, PLANES: the 256 colours the program asks for */
        case 38: r = 0x7f99; break;                          /* RASTERCAPS with RC_PALETTE */
        case 104: r = 256; break; case 106: r = 20; break; case 108: r = 18; break;
        default: r = 0; break;
        }
        break;
    case API_SetStretchBltMode: r = 1; break;
    case API_CreateFontA: { uint32_t h = h_new(H_FONT); int32_t ht = (int32_t)ARG(0); g_h[h - H_BASE].font_h = ht < 0 ? -ht : ht; r = h; break; }
    case API_SelectObject: {
        uint32_t o = ARG(1);
        if (h_get(o, H_FONT)) { r = g_dc_font ? g_dc_font : H_BASE + NH + 1; g_dc_font = o; }
        else r = 0;
        break;
    }
    case API_DeleteObject: { HObj *o = (ARG(0) > H_BASE && ARG(0) < H_BASE + NH) ? &g_h[ARG(0) - H_BASE] : NULL; if (o) o->type = H_NONE; r = 1; break; }
    case API_EnumFontFamiliesA: {
        /* the TrueType Shift-JIS families of a Japanese Windows */
        static const char *const fam[] = {
            "\x82\x65\x82\x60\x20\x82\xdb\x82\xdb\x82\xe9",                           /* FA Poporu, the one it asks for: whatever font there is stands in for it */
            "\x82\x6c\x82\x72\x20\x83\x53\x83\x56\x83\x62\x83\x4e",           /* ＭＳ ゴシック */
            "\x82\x6c\x82\x72\x20\x82\x6f\x83\x53\x83\x56\x83\x62\x83\x4e",  /* ＭＳ Ｐゴシック */
            "\x82\x6c\x82\x72\x20\x96\xbe\x92\xa9",                               /* ＭＳ 明朝 */
            "\x82\x6c\x82\x72\x20\x82\x6f\x96\xbe\x92\xa9",                      /* ＭＳ Ｐ明朝 */
            NULL };
        char want[64]; str_get(want, ARG(1), sizeof want);
        uint32_t lf = heap_alloc(64, 1), tm = heap_alloc(64, 1);
        r = 1;
        for (int k = 0; fam[k] && r; k++) {
            if (ARG(1) && strcmp(want, fam[k]) != 0) continue;
            mem_set(lf, 0, 60);
            WR(lf, 4, 16); WR(lf + 16, 4, 400); WR(lf + 23, 1, 128); WR(lf + 27, 1, 0x31);
            mem_put(lf + 28, fam[k], (uint32_t)strlen(fam[k]) + 1);
            uint32_t a[4] = { lf, tm, 4u, ARG(3) };   /* TRUETYPE_FONTTYPE */
            r = rc_callback(ARG(2), 4, a);
        }
        heap_free(lf); heap_free(tm);
        break;
    }
    case API_GetGlyphOutlineA: {
        HObj *f = h_get(g_dc_font, H_FONT);
        int ht = f ? f->font_h : 16, a, d;
        wa_font_metrics(ht, &a, &d);
        WaGlyph g;
        if (wa_font_glyph((uint16_t)ARG(1), ht, &g) != 0) { r = 0xffffffffu; break; }
        uint32_t gm = ARG(3);
        WR(gm, 4, (uint32_t)(g.w ? g.w : 1)); WR(gm + 4, 4, (uint32_t)(g.h ? g.h : 1));
        WR(gm + 8, 4, (uint32_t)g.ox); WR(gm + 12, 4, (uint32_t)(a - g.oy));
        WR(gm + 16, 2, (uint32_t)((ARG(1) > 0xff) ? ht : ht / 2)); WR(gm + 18, 2, 0);
        uint32_t stride = (((uint32_t)g.w + 31u) / 32u) * 4u, need = stride * (uint32_t)g.h;
        if (!ARG(5) || !ARG(4)) { r = need; break; }
        uint32_t out = ARG(5);
        mem_set(out, 0, ARG(4) < need ? ARG(4) : need);
        for (int y = 0; y < g.h; y++)
            for (int x = 0; x < g.w; x++)
                if (g.bits && g.bits[y * g.w + x]) {
                    uint32_t o = out + (uint32_t)y * stride + (uint32_t)(x >> 3);
                    if (o < out + ARG(4)) WR(o, 1, RD(o, 1) | (0x80u >> (x & 7)));
                }
        r = need; break;
    }
    case API_CreatePalette: {
        uint32_t lp = ARG(0), h = h_new(H_PAL);
        HObj *o = &g_h[h - H_BASE];
        o->npal = (int)RD(lp + 2, 2); if (o->npal > 256) o->npal = 256;
        for (int k = 0; k < o->npal; k++) { uint32_t e = RD(lp + 4 + 4u * (uint32_t)k, 4); o->pal[k] = 0xff000000u | (e & 0xffu) << 16 | (e & 0xff00u) | ((e >> 16) & 0xffu); }
        r = h; break;
    }
    case API_SetPaletteEntries: case API_AnimatePalette: {
        /* AnimatePalette changes the display at once, SetPaletteEntries when it is realized */
        HObj *o = h_get(ARG(0), H_PAL);
        uint32_t s = ARG(1), n = ARG(2), e = ARG(3);
        if (!o) { r = 0; break; }
        for (uint32_t k = 0; k < n && s + k < 256; k++) {
            uint32_t v = RD(e + 4 * k, 4);
            o->pal[s + k] = 0xff000000u | (v & 0xffu) << 16 | (v & 0xff00u) | ((v >> 16) & 0xffu);
            if (i == API_AnimatePalette && ARG(0) == g_dc_pal) g_hwpal[s + k] = o->pal[s + k];
        }
        if (i == API_AnimatePalette) recolour();
        r = n; break;
    }
    case API_SelectPalette: r = g_dc_pal; g_dc_pal = ARG(1); break;
    case API_RealizePalette: {
        HObj *o = h_get(g_dc_pal, H_PAL);
        if (o) { memcpy(g_hwpal, o->pal, sizeof g_hwpal); recolour(); }
        r = 256; break;
    }
    case API_GetDC: case API_BeginPaint: r = HDC_WIN; if (i == API_BeginPaint) { g_invalid = 0; mem_set(ARG(1), 0, 64); WR(ARG(1), 4, HDC_WIN); WR(ARG(1) + 16, 4, 640); WR(ARG(1) + 20, 4, SCR_H); } break;
    case API_ReleaseDC: case API_EndPaint: r = 1; break;
    case API_StretchDIBits: {
        /* hdc, xD, yD, wD, hD, xS, yS, wS, hS, bits, bmi, usage, rop: yS counts from the bottom */
        int hS = (int)ARG(8);
        blit_dib((int)ARG(1), (int)ARG(2), (int)ARG(3), (int)ARG(4),
                 (int)ARG(5), (int)ARG(6), (int)ARG(7), hS, ARG(9), ARG(10));
        r = (uint32_t)hS; break;
    }
    /* USER32: the window */
    case API_RegisterClassExA: g_wndproc = RD(ARG(0) + 8, 4); r = 0xc001; break;
#ifdef LVNSX
    case API_LoadCursorA: use_cursor(); r = 0x00b00010u; break;   /* the class's pointer: MAX_CURSOR, the only one */
    case API_LoadIconA: r = 0x00b00010u; break;
#else
    case API_LoadIconA: case API_LoadCursorA: r = 0x00b00010u; break;   /* the arrow of Windows */
#endif
    case API_GetSystemMetrics:
        switch (ARG(0)) { case 0: r = 1920; break; case 1: r = 1080; break; case 4: r = 19; break; case 5: case 6: r = 1; break;
                          case 7: case 8: r = 3; break; case 15: r = 19; break; case 32: case 33: r = 4; break; default: r = 0; break; }
        break;
    case API_CreateWindowExA: {
        str_get(g_title, ARG(2), sizeof g_title);
        uint32_t cs = heap_alloc(48, 1);
        WR(cs + 0, 4, ARG(11)); WR(cs + 4, 4, ARG(10)); WR(cs + 8, 4, ARG(9)); WR(cs + 12, 4, ARG(8));
        WR(cs + 16, 4, ARG(7)); WR(cs + 20, 4, ARG(6)); WR(cs + 24, 4, ARG(5)); WR(cs + 28, 4, ARG(4));
        WR(cs + 32, 4, ARG(3)); WR(cs + 36, 4, ARG(2)); WR(cs + 40, 4, ARG(1)); WR(cs + 44, 4, ARG(0));
        /* Windows sends WM_CREATE before CreateWindowEx returns; this game runs
           its whole session inside that message (0x4386fb -> 0x438010) */
        uint32_t args[4] = { HWND_MAIN, 0x01, 0, cs };
        rc_callback(g_wndproc, 4, args);
        r = HWND_MAIN;
        break;
    }
    case API_UpdateWindow: if (g_invalid) { g_invalid = 0; send(0x0f, 0, 0); } r = 1; break;
    case API_SetWindowPos: {
        /* hwnd, after, x, y, cx, cy, flags: a resize comes back as WM_SIZE at once */
        uint32_t fl = ARG(6);
        if (!(fl & 1u)) {   /* not SWP_NOSIZE */
            int cx = (int)ARG(4), cy = (int)ARG(5);
            g_client_w = cx - g_adj_w; g_client_h = cy - g_adj_h;   /* without the frame */
            if (getenv("RC_TRACE")) fprintf(stderr, "[win] window %dx%d -> client %dx%d\n", cx, cy, g_client_w, g_client_h);
            if (g_client_w < 1) g_client_w = 640;
            if (g_client_h < 1) g_client_h = SCR_H;
            send(0x05, 0, ((uint32_t)g_client_h << 16) | (uint32_t)g_client_w);
        }
        r = 1; break;
    }
    case API_SetForegroundWindow: r = 1; break;
    case API_EnumWindows: r = 1; break;   /* no other window: no second copy running */
    case API_GetWindowTextA: { uint32_t n = (uint32_t)strlen(g_title), cap = ARG(2); if (n + 1 > cap) n = cap ? cap - 1 : 0; mem_put(ARG(1), g_title, n); WR(ARG(1) + n, 1, 0); r = n; break; }
    case API_GetWindowTextLengthA: r = (uint32_t)strlen(g_title); break;
    case API_GetStockObject: r = 0x00b00011u; break;
    case API_SetSysColors: r = 1; break;
    case API_GetSysColor: r = 0xc0c0c0u; break;
    case API_DefWindowProcA:
#ifdef LVNSX
        if (ARG(1) == 0x10) send(2, 0, 0);   /* WM_CLOSE: WM_DESTROY, where the program ends */
#endif
        r = 0; break;
    /* menus: the handle is the resource's number; overlay.c shows the items that matter */
    case API_LoadMenuA: r = ARG(1); break;
#ifndef LVNSX
    case API_SetMenu: g_menu = (int)ARG(1); r = 1; break;
    case API_ModifyMenuA: if (ARG(1) - 40000u < 16u) g_menu_checked[ARG(1) - 40000u] = (ARG(2) & 8u) != 0; r = 1; break;
    case API_GetMenuState: r = rc_menu_checked((int)ARG(1)) ? 8u : 0; break;
#endif
    case API_GetMenu: r = (uint32_t)rc_menu(); break;
    case API_DialogBoxParamA: {
        /* A modal dialog run the way a player who just presses Enter would:
           WM_INITDIALOG, then the default button (IDOK) */
        uint32_t proc = ARG(3), lp = ARG(4);
        g_dlg_ended = 0; g_dlg_result = 0; g_lb_n = 0; g_lb_sel = -1;
        uint32_t a[4] = { HWND_DLG, 0x110, 0, lp };
        rc_callback(proc, 4, a);
        if (!g_dlg_ended) { uint32_t c[4] = { HWND_DLG, 0x111, 1, 0 }; rc_callback(proc, 4, c); }
        r = g_dlg_ended ? g_dlg_result : 1;
        break;
    }
    case API_EndDialog: g_dlg_ended = 1; g_dlg_result = ARG(1); r = 1; break;
    case API_SendDlgItemMessageA:
        /* the dialog's list box */
        switch (ARG(2)) {
#ifdef LVNSX
#endif
        case 0x180: r = g_lb_n < 64 ? (uint32_t)g_lb_n++ : 0xffffffffu; break;   /* LB_ADDSTRING */
        case 0x184: g_lb_n = 0; g_lb_sel = -1; r = 0; break;                      /* LB_RESETCONTENT */
        case 0x186: g_lb_sel = (int)ARG(3); r = 0; break;                         /* LB_SETCURSEL */
        case 0x188: r = g_lb_sel < 0 && g_lb_n ? 0 : (uint32_t)g_lb_sel; break;                                /* LB_GETCURSEL */
        case 0x18b: r = (uint32_t)g_lb_n; break;                                  /* LB_GETCOUNT */
        default: r = 0; break;
        }
        break;
    case API_MessageBoxA: {
        char t[256], c[128]; str_get(t, ARG(1), sizeof t); str_get(c, ARG(2), sizeof c);
        fprintf(stderr, "[win] MessageBox: %s / %s\n", c, t);
        /* When the program is being closed from outside there is nobody to ask. */
        int kind = (int)(ARG(3) & 15), two = kind != 0, ans = g_quit ? 0 : -1;
        if (ans < 0) {
            ov_ask(t, two ? 2 : 1, kind == 4);
            present();
            while ((ans = ov_answer()) < 0) {
                pump();
                if (g_quit) ans = two;   /* closed meanwhile: as if cancelled */
                if (ans >= 0) { ov_ask_close(); break; }
                rc_delay(5);
            }
            present();
        }
        r = kind == 4 ? (ans ? 7 : 6) : ans ? 2 : 1;   /* IDNO, IDYES, IDCANCEL, IDOK */
        break;
    }
    /* messages */
    case API_PostMessageA: post(ARG(1), ARG(2), ARG(3)); r = 1; break;
    case API_PostQuitMessage: post(0x12, ARG(0), 0); r = 0; break;
    case API_PeekMessageA:
#ifdef LVNSX
        /* what its waits call over and over; the processor rests when nothing came */
        if (g_qh == g_qt && !g_invalid) {
            static uint32_t last, asked;
            uint32_t now = rc_ticks();
            if (g_vstep) { vclock_move(g_vstep); pump(); }
            else if (now != last) { last = now; asked = 0; pump(); }
            else if (++asked > 4) { asked = 0; rc_delay(1); }
        }
#else
        pump();
#endif
        r = (uint32_t)take(ARG(0), (ARG(4) & 1u) != 0); break;
    case API_GetMessageA:
        if (g_thread_fn) { uint32_t f = g_thread_fn; g_thread_fn = 0; rc_callback(f, 1, &g_thread_arg); }
        for (;;) {
            pump();
            if (take(ARG(0), 1)) { r = RD(ARG(0) + 4, 4) == 0x12 ? 0u : 1u; break; }
            rc_delay(5);
        }
        break;
    case API_TranslateMessage: r = 0; break;
    case API_DispatchMessageA: r = dispatch(ARG(0)); break;
    case API_GetKeyboardState: mem_put(ARG(0), g_keys_seen, 256); r = 1; break;
    case API_GetAsyncKeyState:
#ifdef LVNSX   /* read after every message (0x40bd20): as of that message, or a quick press is lost */
        r = g_keys_seen[ARG(0) & 255] & 0x80 ? 0x8000u : 0; break;
#endif
        r = g_keys[ARG(0) & 255] & 0x80 ? 0x8000u : 0; break;
    case API_GetInputState: run_messages(); r = g_keys[0x0d] >> 7 | g_keys[1] >> 7; break;
    case API_PointerInUse: r = (uint32_t)g_pointer_used; break;
    case API_PokeKey: r = g_poke_at && rc_ticks() - g_poke_at < 300; g_poke_at = 0; break;    /* one pressed while nobody asked is lost */
    case API_OtherCd: audio_other_cd((int)ARG(0)); r = 0; break;
    case API_LogoWait: {   /* how long the finished logo stays: 1 s, or until its tune is over; the track ends in the CD's 2 s of silence */
        int left = audio_music_remaining_ms() - 2000;
        r = left > 1000 ? (uint32_t)left : 1000u; break;
    }
    case API_ClientToScreen: r = 1; break;
    case API_SetCursorPos: rc_mouse_move((int)ARG(0), (int)ARG(1)); r = 1; break;
    /* sound */
    case API_waveOutOpen:
        if (ARG(5) & 1u) { r = 0; break; }   /* WAVE_FORMAT_QUERY */
        if (ARG(0)) WR(ARG(0), 4, H_BASE);
        if (trace) { uint32_t f = ARG(2); fprintf(stderr, "[wave] format %u, %u ch, %u Hz, %u bits\n", RD(f, 2), RD(f + 2, 2), RD(f + 4, 4), RD(f + 14, 2)); }
        g_wave_rate = RD(ARG(2) + 4, 4);
        g_wave_cb = ((ARG(5) & 0x70000u) == 0x10000u) ? ARG(3) : 0;
        r = 0; break;
    case API_waveOutClose: audio_se_stop(); g_wave_hdr = 0; r = 0; break;
    case API_waveOutPrepareHeader: WR(ARG(1) + 16, 4, RD(ARG(1) + 16, 4) | 2u); r = 0; break;
    case API_waveOutUnprepareHeader: WR(ARG(1) + 16, 4, RD(ARG(1) + 16, 4) & ~2u); r = 0; break;
    case API_waveOutWrite: {
        uint32_t h = ARG(1), data = RD(h, 4), len = RD(h + 4, 4), fl = RD(h + 16, 4), loops = RD(h + 20, 4);
        if (trace) fprintf(stderr, "[wave] write %u bytes, flags %x, loops %u, at %u ms\n", len, fl, loops, rc_ticks());
        audio_se_stop();
        free(g_wave_pcm);
        uint32_t ns = len / 2;                      /* 16 bit */
        if (g_wave_rate == 22050) {                 /* the mixer's own rate */
            uint8_t *copy = (uint8_t *)malloc(len + 2);
            if (!copy) { r = 7; break; }
            mem_get(copy, data, len);
            audio_se_load((const int16_t *)(void *)copy, ns);
            free(copy);
            g_wave_pcm = NULL;
            goto loaded;
        }
                                                    /* 11025 Hz: twice for the mixer's 22050 */
        g_wave_pcm = (int16_t *)malloc(ns * 4 + 4);
        if (!g_wave_pcm) { r = 7; break; }
        for (uint32_t k = 0; k < ns; k++) {
            int s0 = (int16_t)RD(data + 2 * k, 2), s1 = k + 1 < ns ? (int16_t)RD(data + 2 * k + 2, 2) : s0;
            g_wave_pcm[2 * k] = (int16_t)s0; g_wave_pcm[2 * k + 1] = (int16_t)((s0 + s1) / 2);
        }
        audio_se_load(g_wave_pcm, ns * 2);
    loaded:
        audio_se_play(!(fl & 4u) ? 1 : loops == 0xffffffffu ? 0 : loops ? (int)loops : 1, 0);
        g_wave_hdr = h;
        WR(h + 16, 4, (fl | 0x10u) & ~1u);   /* WHDR_INQUEUE */
        r = 0; break;
    }
    case API_waveOutPause: case API_waveOutRestart: r = 0; break;   /* never called */
    case API_waveOutReset: audio_se_stop(); wave_done(); r = 0; break;
    case API_mciSendCommandA: r = mci(ARG(0), ARG(1), ARG(2), ARG(3)); break;
#ifdef LVNSX
    /* ---- what only LVNSX.EXE calls ---- */
    /* the C runtime's start and end */
    case API_GetVersion: r = 0xc0000004u; break;   /* Windows 95 */
    case API_GetCommandLineA: {
        static uint32_t s; if (!s) { s = heap_alloc(32, 1); mem_put(s, EXE_NAME, sizeof EXE_NAME); }
        r = s; break;
    }
    case API_GetEnvironmentStringsW: r = 0; break;   /* not on Windows 95: the runtime falls back to the A form */
    case API_GetEnvironmentStrings: { static uint32_t s; if (!s) s = heap_alloc(16, 1); r = s; break; }
    case API_FreeEnvironmentStringsA: case API_FreeEnvironmentStringsW: r = 1; break;
    case API_GetModuleHandleA: r = ARG(0) ? 0 : RC_IMG_VA; break;
    case API_GetModuleFileNameA: {
        const char *p = FAKE_DIR EXE_NAME;
        uint32_t n = (uint32_t)strlen(p), cap = ARG(2);
        if (n + 1 > cap) n = cap ? cap - 1 : 0;
        mem_put(ARG(1), p, n); WR(ARG(1) + n, 1, 0);
        r = n; break;
    }
    case API_GetStartupInfoA: mem_set(ARG(0), 0, 68); WR(ARG(0), 4, 68); break;
    case API_GetStdHandle: r = 0xffffffffu; break;
    case API_GetFileType: r = 0; break;
    case API_SetHandleCount: r = ARG(0); break;
    case API_GetACP: case API_GetOEMCP: r = 932; break;
    case API_GetCPInfo: {
        uint32_t p = ARG(1);
        mem_set(p, 0, 20);
        WR(p, 4, 2); WR(p + 4, 1, '?');
        WR(p + 6, 1, 0x81); WR(p + 7, 1, 0x9f); WR(p + 8, 1, 0xe0); WR(p + 9, 1, 0xfc);
        r = 1; break;
    }
    case API_WideCharToMultiByte: r = 0; break;
    case API_GetCurrentProcess: r = 0xffffffffu; break;
    case API_TerminateProcess: case API_ExitProcess: audio_quit(); rc_win32_quit(); next_go(); exit(0);
    case API_UnhandledExceptionFilter: case API_RtlUnwind: case API_GetProcAddress: case API_LoadLibraryA: r = 0; break;
    case API_WriteFile: {
        char buf[512]; uint32_t n = ARG(2), k = n < sizeof buf - 1 ? n : (uint32_t)sizeof buf - 1;
        mem_get(buf, ARG(1), k); buf[k] = 0;
        fputs(buf, stderr);
        if (ARG(3)) WR(ARG(3), 4, n);
        r = 1; break;
    }
    case API_HeapCreate: r = h_new(H_HEAP); break;
    case API_HeapAlloc: r = heap_alloc(ARG(2), 1); break;
    case API_HeapFree: heap_free(ARG(2)); r = 1; break;
    /* memory */
    case API_LocalAlloc: r = heap_alloc(ARG(1), 1); break;
    case API_LocalLock: case API_GlobalWire: r = ARG(0); break;
    case API_LocalUnlock: case API_GlobalUnWire: r = 0; break;
    case API_LocalFree: heap_free(ARG(0)); r = 0; break;
    /* files, time */
    case API_GetCurrentDirectoryA: {
        uint32_t n = sizeof(FAKE_DIR) - 2;           /* without the last backslash */
        if (ARG(0) > n) { mem_put(ARG(1), FAKE_DIR, n); WR(ARG(1) + n, 1, 0); }
        r = n; break;
    }
    case API_GetLocalTime: {                         /* the date in a saved game */
        time_t t = g_vstep ? (time_t)(900000000 + g_vt / 1000) : time(NULL); struct tm *u = localtime(&t);
        uint16_t st[8] = { (uint16_t)(u->tm_year + 1900), (uint16_t)(u->tm_mon + 1), (uint16_t)u->tm_wday, (uint16_t)u->tm_mday,
                           (uint16_t)u->tm_hour, (uint16_t)u->tm_min, (uint16_t)u->tm_sec, 0 };
        mem_put(ARG(0), st, 16); break;
    }
    /* the window: always 640 x 400, never an icon nor the full screen */
    case API_IsIconic: case API_IsZoomed: r = 0; break;
    case API_ShowWindow: send(0x05, 0, ((uint32_t)SCR_H << 16) | 640u); send(0x06, 1, 0); g_invalid = 1; r = 0; break;
    case API_GetFocus: r = HWND_MAIN; break;
    case API_AdjustWindowRect: case API_MoveWindow: case API_DrawMenuBar: r = 1; break;
    case API_EnableMenuItem: case API_CheckMenuItem: r = 0; break;
    case API_EnumDisplaySettingsA: r = 0; break;     /* no other modes: "Full Screen" stays grey */
    case API_ChangeDisplaySettingsA: case API_ExitWindowsEx: r = 0; break;
    case API_InvalidateRect: g_invalid = 1; r = 1; break;
    case API_SendMessageA: r = send(ARG(1), ARG(2), ARG(3)); break;
    /* drawing */
    case API_GetWindowDC: r = HDC_WIN; break;
    case API_UpdateColors: recolour(); r = 1; break;
    case API_SetDIBitsToDevice:
        /* hdc, xD, yD, w, h, xS, yS, first line, lines, bits, bmi, usage */
        blit_dib((int)ARG(1), (int)ARG(2), (int)ARG(3), (int)ARG(4), (int)ARG(5), (int)ARG(6), (int)ARG(3), (int)ARG(4), ARG(9), ARG(10));
        r = ARG(8); break;
    case API_PatBlt: r = 1; break;                   /* only for the borders of the full screen */
    /* sound */
    case API_auxGetNumDevs: r = 1; break;
    case API_auxGetDevCapsA: { uint32_t p = ARG(1); mem_set(p, 0, ARG(2)); WR(p + 40, 2, 1); WR(p + 44, 4, 3); r = 0; break; }   /* AUXCAPS_VOLUME, LRVOLUME: it fades */
    case API_auxGetVolume: case API_waveOutGetVolume: if (ARG(1)) WR(ARG(1), 4, 0xffffffffu); r = 0; break;
    case API_auxSetVolume: audio_music_set_volume((int)(((ARG(1) & 0xffffu) + 255u) >> 8)); r = 0; break;
    case API_waveOutSetVolume: audio_se_set_volume((int)(((ARG(1) & 0xffffu) + 255u) >> 8)); r = 0; break;
#endif
    default:
        fprintf(stderr, "[win] %s not done\n", k_api[i].name);
        r = 0; break;
    }
    if (trace && i != API_mciSendCommandA) fprintf(stderr, "[api]   -> %x\n", r);
    ret(i, r);
}

/* ---- set-up ---- */
int rc_win32_init(const char *game_dir, const char *save_dir, int scale) {
    vclock_init();
    snprintf(g_game_dir, sizeof g_game_dir, "%s", game_dir);
    snprintf(g_save_dir, sizeof g_save_dir, "%s", save_dir);
    rc_save_recover();
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS | SDL_INIT_GAMECONTROLLER) != 0) return -1;
#ifdef __SWITCH__
    g_win = SDL_CreateWindow(EXE_NAME, 0, 0, 1280, 720, SDL_WINDOW_FULLSCREEN);
    (void)scale;
#else
    g_win = SDL_CreateWindow(EXE_NAME, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 640 * scale, SCR_H * scale, SDL_WINDOW_RESIZABLE);
#endif
    if (!g_win) return -1;
#ifdef __SWITCH__
    g_ren = SDL_CreateRenderer(g_win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);   /* as lvns3 */
    if (!g_ren) g_ren = SDL_CreateRenderer(g_win, -1, SDL_RENDERER_SOFTWARE);
#else
    g_ren = SDL_CreateRenderer(g_win, -1, 0);
#endif
    if (!g_ren) return -1;
#ifndef __SWITCH__
    SDL_RenderSetLogicalSize(g_ren, 640, SCR_H);
#endif
    g_tex = SDL_CreateTexture(g_ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, 640, SCR_H);
    if (!g_tex) return -1;
    rc_mkdir(g_save_dir);
    return 0;
}

/* ---- for the port's menus (overlay.c) ---- */
void rc_vk(int vk, int down) {
    if (vk <= 0 || vk > 0xff) return;
    if (down) g_keys[vk] = (uint8_t)(0x80 | ((g_keys[vk] & 1) ^ 1));
    else g_keys[vk] &= 1;
    post(down ? 0x100u : 0x101u, (uint32_t)vk, down ? 1u : 0xc0000001u);
}

void rc_rclick(int down) {
    g_keys[2] = down ? 0x80 : 0;
    uint32_t mk = (g_keys[1] & 0x80 ? 1u : 0u) | (g_keys[2] & 0x80 ? 2u : 0u);
    post(down ? 0x204u : 0x205u, mk, g_mouse_lp);
}

void rc_lclick(int down) {
    g_keys[1] = down ? 0x80 : 0;
    uint32_t mk = (g_keys[1] & 0x80 ? 1u : 0u) | (g_keys[2] & 0x80 ? 2u : 0u);
    post(down ? 0x201u : 0x202u, mk, g_mouse_lp);
}

void rc_mouse_move(int x, int y) {
    uint32_t mk = (g_keys[1] & 0x80 ? 1u : 0u) | (g_keys[2] & 0x80 ? 2u : 0u);
    g_mouse_lp = ((uint32_t)y << 16) | (uint16_t)x;
    post(0x200, mk, g_mouse_lp);
}

void rc_mouse_at(int wx, int wy, int *x, int *y) { uint32_t l = to_game(wx, wy); *x = (int)(l & 0xffff); *y = (int)(l >> 16); }

void rc_mouse_get(int *x, int *y) { *x = (int)(g_mouse_lp & 0xffff); *y = (int)(g_mouse_lp >> 16); }

#ifdef LVNSX
void rc_drop_click(void) { g_keys[1] = 0; }
#endif
void rc_release_keys(void) {
    for (int vk = 3; vk < 256; vk++)
        if (g_keys[vk] & 0x80) { g_keys[vk] &= 1; post(0x101, (uint32_t)vk, 0xc0000001u); }
    if (g_keys[1] & 0x80) { g_keys[1] = 0; post(0x202, 0, g_mouse_lp); }
    if (g_keys[2] & 0x80) { g_keys[2] = 0; post(0x205, 0, g_mouse_lp); }
}

void rc_picture(const uint32_t *argb) { memcpy(g_fb, argb, sizeof(uint32_t) * 640 * SCR_H); present(); }
void rc_script(void) { script_keys(); shots(); }
void rc_close(void) { g_quit = 1; g_quit_at = rc_ticks(); }
int rc_closing(void) { return g_quit; }
void rc_apply_video(void) {
    if (!g_win || !g_ren || !g_tex) return;
    int m = ov_scale_mode();
    SDL_SetTextureScaleMode(g_tex, m == 0 ? SDL_ScaleModeLinear : SDL_ScaleModeNearest);
#ifndef __SWITCH__
    SDL_RenderSetIntegerScale(g_ren, m == 2 ? SDL_TRUE : SDL_FALSE);
#endif
    present();
}

#ifdef LVNSX
/* The pointer of the window's class is the exe's own, a quill of 32x32 in black and white (resource type 1).
 * A mouse gets it from SDL; the stick's pointer is drawn with it (overlay.c). */
static void use_cursor(void) {
    uint32_t pe = RC_IMG_VA + RD(RC_IMG_VA + 60, 4), dir = RC_IMG_VA + RD(pe + 24 + 112, 4), at = dir, to = 0;
    if (dir == RC_IMG_VA) return;
    for (int level = 0; level < 3; level++) {   /* the type, the name, the language */
        uint32_t n = RD(at + 12, 2) + RD(at + 14, 2), i = 0;
        while (i < n && level == 0 && RD(at + 16 + 8 * i, 4) != 1) i++;
        if (i >= n) return;
        to = RD(at + 20 + 8 * i, 4);
        if ((to >> 31) != (level < 2)) return;
        at = dir + (to & 0x7fffffffu);
    }
    uint32_t b = RC_IMG_VA + RD(at, 4), w = RD(b + 8, 4), h = RD(b + 12, 4) / 2, x = b + 4 + 40 + 8, a = x + 128;
    if (RD(at + 4, 4) < 4 + 40 + 8 + 256 || w != 32 || h != 32 || RD(b + 18, 2) != 1) return;
    uint8_t pix[32 * 32], data[128], mask[128];   /* 0 clear, 1 black, 2 white */
    memset(data, 0, sizeof data); memset(mask, 0, sizeof mask);
    for (int j = 0; j < 32; j++)
        for (int i = 0; i < 32; i++) {
            uint32_t o = (uint32_t)(31 - j) * 4 + (uint32_t)i / 8, bit = 0x80u >> (i & 7);
            int clear = (RD(a + o, 1) & bit) != 0, white = (RD(x + o, 1) & bit) != 0;
            pix[j * 32 + i] = clear ? (white ? 1 : 0) : white ? 2 : 1;   /* "invert" has no place here: black */
            if (pix[j * 32 + i]) mask[j * 4 + i / 8] |= (uint8_t)bit;
            if (pix[j * 32 + i] == 1) data[j * 4 + i / 8] |= (uint8_t)bit;
        }
    ov_cursor(pix, (int)RD(b, 2), (int)RD(b + 2, 2));
    SDL_Cursor *c = SDL_CreateCursor(data, mask, 32, 32, (int)RD(b, 2), (int)RD(b + 2, 2));
    if (c) SDL_SetCursor(c);
}
#endif

void rc_win32_quit(void) {
#ifdef LVNSX
    play_flush();
#endif
    if (g_tex) SDL_DestroyTexture(g_tex);
    if (g_ren) SDL_DestroyRenderer(g_ren);
    if (g_win) SDL_DestroyWindow(g_win);
    SDL_Quit();
    wa_font_quit();   /* the next program of the same process could not open the system's font otherwise */
}
