/* Reading on by itself, skipping, and what has been read, for LVNSX.EXE.
 * The program's own two ways of skipping are still in it without a way to them: g_skip, which its older sister's
 * menu called 次の選択肢まで進む (everything passes at once, a choice ends it), and g_skip_on, 見た文章は速く
 * (the text is there at once and does not wait inside a message).  The port turns them on.
 * The program notes what has been read by the scenario only and forgets it with a new game, so the port keeps its
 * own list, by the message, in <save>/lvnsx_seen.dat.
 * tools/port.py puts rc_enter() and rc_leave() around the functions of AROUND.  Not in the translated exe.c. */
#ifdef LVNSX
#include "recomp_rt.h"
#include "lvnsx_port.h"
#include "overlay.h"
#include <stdlib.h>
#include <string.h>

enum {
    MODE = 0x41c76c,        /* 0 the title, 1 a new game begins, 3 the logos, 4 the story, 6 the staff roll */
    MSG_END = 0x41c846, FLAGS = 0x4192d8,
    SKIP = 0x41c75a, SKIP_ON = 0x41c7d0, CAN_SKIP = 0x41c6fc,
    CURSOR_ON = 0x4176ba,   /* the mark at the end of a text over a swaying picture waits for a key */
    SCN = 0x4193ea, MENU_X = 0x41947e, MENU_Y = 0x419480, FRONT = 0x419378, BACK = 0x41c528
};
enum { F_OK = 0x20, F_MENU = 0x10, F_HIDE = 0x40 };
enum { RCLICK_MENU = 0x401db0, MENU_RUN = 0x401f20, WAIT_ICON = 0x404630, GAME_RUN = 0x40b480, LEAF_LOGO = 0x40b5f0,
       WAIT_CONFIRM = 0x40c3c0, STATE_RETURN = 0x40e800, CHOICE = 0x40ea00, LOG_VIEW = 0x410920, LOG_ADD = 0x410c10,
       SCN_LOAD = 0x401bc0, BUFFER_COPY = 0x40c050, PRESENT_ALL = 0x40c460 };

static int s_rclick, s_menu, s_icon, s_confirm, s_log, s_logo, s_load;   /* the functions that are running */
static int s_game_menu;     /* the innermost menu is a choice of the story: the right button opens the game's menu */
static int s_choice;        /* 1: in a choice, 2: and it has been made */
static int s_logo_end;
static int s_auto, s_hold, s_latched;
static int s_set;           /* g_skip is on by the port's doing */
static int s_want_log;
static uint32_t s_wait_at; static int s_waiting;

/* ---- what has been read ---- */
static uint8_t s_seen[256 * 32];
static int s_cur = -1, s_cur_seen, s_dirty;
static uint32_t s_written;
static char s_file[1100];
static void flush(int now) {
    if (!s_dirty || !s_file[0] || (!now && rc_ticks() - s_written < 15000)) return;
    s_written = rc_ticks();
    FILE *f = rc_save_open(s_file, "wb");
    if (!f) return;
    fwrite(s_seen, 1, sizeof s_seen, f);
    if (rc_save_close(f, s_file) == 0) s_dirty = 0;
}
static void read_through(void) {   /* the message has been left by going on */
    if (s_cur >= 0 && !(s_seen[s_cur >> 3] & 1 << (s_cur & 7))) { s_seen[s_cur >> 3] |= (uint8_t)(1 << (s_cur & 7)); s_dirty = 1; }
    s_cur = -1;
}
void play_init(const char *save_dir) {
    snprintf(s_file, sizeof s_file, "%s/lvnsx_seen.dat", save_dir);
    FILE *f = fopen(s_file, "rb");
    if (!f) return;
    if (fread(s_seen, 1, sizeof s_seen, f) != sizeof s_seen) memset(s_seen, 0, sizeof s_seen);
    fclose(f);
}
void play_flush(void) { flush(1); }
void play_forget(void) { s_cur = -1; s_cur_seen = 0; }

/* ---- skipping ---- */
static int story(void) { return RD(MODE, 2) == 4; }
static int allowed(void) { return cfg.skip_all || s_cur_seen; }
static void skip_off(void) {
    if (s_set) WR(SKIP, 2, 0);
    s_set = s_latched = 0;
}
int  play_auto(void) { return s_auto; }
void play_set_auto(int on) { s_auto = on; s_waiting = 0; if (on) skip_off(); }
void play_hold_skip(int down) { s_hold = down; }
void play_toggle_skip(void) {
    if (s_latched) { skip_off(); return; }
    if (story() && allowed() && !s_menu && !s_rclick && !s_log) { s_latched = 1; s_auto = 0; }
}
int play_stop_skip(void) { int was = s_latched; if (was) skip_off(); return was; }

/* What B is: it takes back in a menu, and hides the text elsewhere (there is nothing to take back in a choice). */
#ifndef LVNSX_SRC
int play_b_cancels(void) { return 1; }      /* the translated program does not tell */
#else
int play_b_cancels(void) { return s_menu && !s_game_menu; }
#endif

int play_in_log(void) { return s_log > 0; }
/* X: the program reads back only from its menu; the way there is taken without showing the menu (play_hook). */
void play_log(void) {
    if (s_log) WR(FLAGS, 2, RD(FLAGS, 2) | F_HIDE);
    else if (story() && !s_rclick && !s_confirm && (s_icon || s_game_menu)) { s_want_log = 1; WR(FLAGS, 2, RD(FLAGS, 2) | F_MENU); }
}
int play_hook(uint32_t fn) {
    if (fn != RCLICK_MENU || !s_want_log) return 0;
    s_want_log = 0;
    uint32_t a[2] = { RD(FRONT, 4), RD(BACK, 4) }, none = 0;
    rc_callback(BUFFER_COPY, 2, a);
    rc_callback(PRESENT_ALL, 1, &none);
    WR(FLAGS, 2, 0);            /* or it would leave at once; the menu clears them as well */
    rc_callback(LOG_VIEW, 0, NULL);
    WR(MENU_X, 2, 16); WR(MENU_Y, 2, 10);       /* as the menu leaves them */
    return 1;
}

/* ---- the functions of the program ---- */
static struct { int game; } s_outer[8];
void rc_enter(uint32_t fn, const uint32_t *a) {
    switch (fn) {
    case LEAF_LOGO: s_logo = 1; s_logo_end = 0; WR(FLAGS, 2, 0); break;
    case RCLICK_MENU: s_rclick++; break;
    case MENU_RUN:
        skip_off();
        if (s_menu < 8) s_outer[s_menu].game = s_game_menu;
        s_menu++;
        s_game_menu = a[5] != 0 && story();
        break;
    case WAIT_ICON: s_icon += a[5] != 0; s_waiting = 0; flush(0); break;
    case WAIT_CONFIRM: s_confirm++; s_waiting = 0; break;
    case LOG_VIEW: s_log++; break;
    case CHOICE: s_choice = 1; break;
    case SCN_LOAD: s_load++; break;
    case GAME_RUN: play_forget(); skip_off(); s_choice = 0; break;
    case STATE_RETURN:
        if (s_rclick) play_forget(); else read_through();
        break;
    case LOG_ADD: {     /* a text begins; the entry chosen is noted this way as well */
        if (s_choice == 2) break;
        read_through();
        s_cur = (int)(RD(SCN, 1) << 8 | (a[0] & 0xff));
        s_cur_seen = s_seen[s_cur >> 3] >> (s_cur & 7) & 1;
        if (!allowed()) skip_off();
        if (cfg.seen_fast) { WR(SKIP_ON, 2, 1); WR(CAN_SKIP, 2, s_cur_seen); }
        break;
    }
    }
}
void rc_leave(uint32_t fn, const uint32_t *a) {
    switch (fn) {
    case LEAF_LOGO:
        s_logo = 0;
        if (s_logo_end) { WR(SKIP, 2, 0); WR(FLAGS, 2, 0); rc_freeze(0); }
        break;
    case RCLICK_MENU:
        s_rclick--;
        if (RD(MSG_END, 2)) play_forget();      /* given up in the middle of the message */
        break;
    case MENU_RUN:
        s_menu--;
        s_game_menu = s_menu < 8 ? s_outer[s_menu].game : 0;
        if (s_choice == 1 && s_menu == 0) s_choice = 2;
        break;
    case WAIT_ICON: s_icon -= a[5] != 0; s_waiting = 0; break;
    case WAIT_CONFIRM: s_confirm--; s_waiting = 0; break;
    case LOG_VIEW: s_log--; s_waiting = 0; break;
    case CHOICE: s_choice = 0; break;
    case SCN_LOAD:          /* it turns skipping off for a scenario that is new in this game */
        s_load--;
        if (s_set) WR(SKIP, 2, 1);
        break;
    case GAME_RUN: read_through(); skip_off(); s_auto = 0; flush(1); break;
    }
}

/* Whenever the program looks for messages. */
void play_tick(void) {
    uint32_t now = rc_ticks(), flags = RD(FLAGS, 2);
    if (s_logo) {
        if (!s_logo_end && !ov_is_open() && (flags & (F_OK | F_MENU | F_HIDE))) { s_logo_end = 1; rc_freeze(1); WR(SKIP, 2, 1); }
        return;
    }
    if (!story()) { skip_off(); s_waiting = 0; return; }
    if (cfg.seen_fast) { WR(SKIP_ON, 2, 1); WR(CAN_SKIP, 2, s_cur_seen); }
    else if (RD(SKIP_ON, 2)) { WR(SKIP_ON, 2, 0); WR(CAN_SKIP, 2, 1); }
    int busy = ov_is_open() || s_menu || s_rclick || s_log || s_want_log;
    if (s_set && !s_load && RD(SKIP, 2) != 1) s_set = s_latched = 0;    /* the program ended it: a key, a choice */
    int want = (s_latched || s_hold) && allowed() && !busy;
    if (want && !s_set) { WR(SKIP, 2, 1); s_set = 1; }
    else if (!want && s_set) { WR(SKIP, 2, 0); s_set = 0; }
    /* the text waits, and the player has not taken it off the picture */
    int waits = s_confirm ? !s_icon : s_icon || RD(CURSOR_ON, 2);
    if (busy || !waits || !(s_auto || (want && s_confirm))) { s_waiting = 0; return; }
    if (!s_waiting) { s_waiting = 1; s_wait_at = now; }
    if (want || now - s_wait_at >= (uint32_t)cfg.auto_ms) { WR(FLAGS, 2, flags | F_OK); s_waiting = 0; }
}
#else
typedef int lvnsx_play_unused;
#endif
