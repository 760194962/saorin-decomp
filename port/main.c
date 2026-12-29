#define SDL_MAIN_HANDLED
#ifdef __SWITCH__
#include <switch.h>
#endif
/* SAORIN.EXE from its decompiled sources (match/, translated by tools/port.py) on the Windows of win32.c;
 * with LVNSX defined, the bonus scenario LVNSX.EXE (lvnsx/exe.c, see recomp_rt.h) instead.
 *
 *   saorin --dir <game directory> [--save <dir>] [--font <ttf>] [--scale n]
 *
 * The game directory is only read; what the game writes goes to the save directory. */
#ifdef LVNSX
#include "recomp_rt.h"
#define TITLE "LVNSX"
#define NEEDS EXE_NAME ", MAXXDATA.PAK and the music folder"
#else
#include "game.h"
#define TITLE "Saorin to Issho"
#define NEEDS EXE_NAME " and all the .PAK files"
#endif
#include "audio.h"
#include "disc.h"
#include "font.h"
#include "overlay.h"

#include <SDL.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

static uint8_t *read_file(const char *path, size_t *len) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *b = (uint8_t *)malloc((size_t)n);
    if (b && fread(b, 1, (size_t)n, f) != (size_t)n) { free(b); b = NULL; }
    fclose(f);
    *len = (size_t)n;
    return b;
}

static Disc g_disc;

/* A disc image next to the game, whatever it is called: the first .cue by name that has CD audio.
 * Without one the music comes from Track02.mp3 and so on. */
static int open_cue(const char *dir) {
    char last[256] = "";
    for (;;) {
        char best[256] = "", p[1300];
        DIR *d = opendir(dir);
        if (!d) return -1;
        struct dirent *e;
        while ((e = readdir(d)) != NULL) {
            size_t n = strlen(e->d_name);
            if (n < 5 || n >= sizeof best || strcasecmp(e->d_name + n - 4, ".cue") != 0) continue;
            if (strcmp(e->d_name, last) > 0 && (!best[0] || strcmp(e->d_name, best) < 0)) strcpy(best, e->d_name);
        }
        closedir(d);
        if (!best[0]) return -1;
        snprintf(p, sizeof p, "%s/%s", dir, best);
        if (disc_open(&g_disc, p) == 0) {
            for (int i = 0; i < g_disc.n; i++) if (g_disc.t[i].audio) return 0;
            disc_close(&g_disc);
        }
        strcpy(last, best);
    }
}

/* The game cannot start: say why. On the Switch nobody sees stderr, and leaving at once looks
 * like a crash, so the text stays on libnx's console until + is pressed. */
static int cannot_start(const char *why, const char *dir) {
    fprintf(stderr, "saorin-nx: %s\n", why);
#ifdef __SWITCH__
    PadState pad;
    consoleInit(NULL);
    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    padInitializeDefault(&pad);
    printf("\n  " TITLE " cannot start\n\n  %s\n\n", why);
    printf("  Game folder: %s\n", dir);
    printf("  It needs " NEEDS ".\n\n  Press + to exit.\n");
    while (appletMainLoop()) {
        padUpdate(&pad);
        if (padGetButtonsDown(&pad) & HidNpadButton_Plus) break;
        consoleUpdate(NULL);
    }
    consoleExit(NULL);
#else
    (void)dir;
#endif
    return 1;
}

int main(int argc, char **argv) {
    const char *dir = ".", *save = "save", *font = NULL;
    int scale = 1;
#ifdef __SWITCH__
    dir = "sdmc:/switch/saorin-nx";   /* the game files go here; saves in its save folder */
    save = "sdmc:/switch/saorin-nx/save";
#endif
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--dir") && i + 1 < argc) dir = argv[++i];
        else if (!strcmp(argv[i], "--save") && i + 1 < argc) save = argv[++i];
        else if (!strcmp(argv[i], "--font") && i + 1 < argc) font = argv[++i];
        else if (!strcmp(argv[i], "--scale") && i + 1 < argc) scale = atoi(argv[++i]);
    }
    if (scale < 1) scale = 1;

    char err[256] = "the program was not found";
    int ok = 0;
    {
        char p[1100];
        size_t len = 0;
        snprintf(p, sizeof p, "%s/%s", dir, EXE_NAME);
        uint8_t *pe = read_file(p, &len);
        if (pe) { ok = rc_load_image(pe, len, err, sizeof err) == 0; free(pe); }
#ifdef LVNSX   /* without it the program shows a message box and ends */
        snprintf(p, sizeof p, "%s/MAXXDATA.PAK", dir);
        FILE *f = fopen(p, "rb");
        if (f) fclose(f);
        else if (ok) { ok = 0; snprintf(err, sizeof err, "MAXXDATA.PAK was not found"); }
#endif
    }
    if (!ok) {
        char why[300];
        snprintf(why, sizeof why, "%s (" EXE_NAME ")", err);
        return cannot_start(why, dir);
    }

    SDL_SetMainReady();
    if (rc_win32_init(dir, save, scale) != 0) {
        char why[300];
        snprintf(why, sizeof why, "SDL: %s", SDL_GetError());
        rc_win32_quit();   /* the console needs the screen */
        return cannot_start(why, dir);
    }
    /* a font the user put next to the game (Switch has no MS Gothic of its own), or the system's; the menu changes it */
    wa_font_scan(dir);
    if (font && *font) wa_font_init(font);
    else {
        static const char *own[] = { "msgothic.ttc", "font.ttc", "font.ttf", NULL };
        int at = wa_font_current();
        for (int k = wa_font_count() - 2; k >= 0; k--) if (wa_font_named_poporu(k)) at = k;
        for (int i = 0; own[i] && at == wa_font_count() - 1; i++)
            for (int k = 0; k < wa_font_count() - 1; k++) if (!strcasecmp(wa_font_name(k), own[i])) { at = k; break; }
        wa_font_select(at);
    }
    ov_init(save);
    rc_apply_video();
    if (audio_init(dir) == 0) {
        if (open_cue(dir) == 0) audio_use_disc(&g_disc);
    }

    esp = RC_STK_TOP - 64u;
#ifdef LVNSX
    PUSH(0u);
    x86_dispatch(RC_ENTRY);   /* leaves by ExitProcess */
#else
    s_WinMain((int32_t)RC_IMG_VA, 0, 0, 10);
#endif
    audio_quit();
    rc_win32_quit();
    return 0;
}
