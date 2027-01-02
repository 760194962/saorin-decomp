/* Saving and loading for LVNSX.EXE.
 * The program can do both (0x4049b0 writes a slot, 0x4048d0 reads one), but no script and no menu of this
 * story asks for it.  What goes into a file is the state it notes down by itself at the start of every
 * message (0x40e7a0).  A load is the program's own way back to the start of a scene (right click,
 * 0x401db0, third line), with the state from the file in place of the scene's.
 * tools/lvnsx.sh puts rc_hook() at the start of four functions. */
#ifdef LVNSX
#include "recomp_rt.h"
#include "overlay.h"
#include "lvnsx_port.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    MODE = 0x41c76c,        /* 0 the title, 1 a new game begins, 3 the logos, 4 the story, 6 the staff roll */
    LEAVE = 0x41c846,       /* 2: the message ends and the script goes on from the state */
    COMMITTED = 0x41a440,   /* the state at the last message, SIZE bytes */
    SIZE = 0x106e
};
static char s_dir[1024];
static int s_noted;         /* COMMITTED belongs to the game being played */
static int s_load;          /* the slot asked for */

static int mode(void) { return (int)RD(MODE, 2); }
void lv_init(const char *save_dir) { snprintf(s_dir, sizeof s_dir, "%s", save_dir); }
int lv_playing(void) { return mode() == 4; }
int lv_can_save(void) { return mode() == 4 && s_noted && !s_load; }
int lv_can_load(void) { return (mode() == 4 || mode() == 0) && !s_load; }

/* The file as 0x404b30 reads it: every byte moved by a running number, a sum at 0x3a.  Looked at here
 * first, since the program ends with a message when it cannot open one. */
int lv_slot(int slot, char *out, size_t cap) {
    char p[1100]; uint8_t b[SIZE + 1];
    snprintf(p, sizeof p, "%s/MAXX_%02d.SAV", s_dir, slot);
    FILE *f = fopen(p, "rb");
    if (!f) return 0;
    size_t n = fread(b, 1, sizeof b, f);
    fclose(f);
    if (n != SIZE) return 0;
    uint8_t k = b[SIZE - 1];
    for (int i = SIZE - 1; i >= 0; i--) { b[i] = (uint8_t)(b[i] - k); k = (uint8_t)(k + 0x57); }
    uint16_t want = (uint16_t)(b[0x3a] | b[0x3b] << 8), sum = 0;
    b[SIZE - 1] = b[0x3a] = b[0x3b] = 0;
    for (int i = 0; i < SIZE; i++) sum = (uint16_t)(sum + b[i]);
    if (sum != want || b[0xae]) return 0;
    if (out) snprintf(out, cap, "%04d/%02d/%02d %02d:%02d:%02d", b[0xa6] | b[0xa7] << 8, b[0xa8], b[0xa9], b[0xaa], b[0xab], b[0xac]);
    return 1;
}

/* The port's own: the program has no way to copy or to remove a slot.  A copy is the file as it is, so the date
 * goes with it; a removed slot has no file, as one that was never used. */
static void slot_path(char *p, size_t cap, int slot) { snprintf(p, cap, "%s/MAXX_%02d.SAV", s_dir, slot); }
int lv_copy(int from, int to) {
    char p[1100]; uint8_t b[SIZE];
    if (from == to || !lv_slot(from, NULL, 0)) return 0;
    slot_path(p, sizeof p, from);
    FILE *f = fopen(p, "rb");
    if (!f) return 0;
    size_t n = fread(b, 1, SIZE, f);
    fclose(f);
    if (n != SIZE) return 0;
    slot_path(p, sizeof p, to);
    if (!(f = rc_save_open(p, "wb"))) return 0;
    fwrite(b, 1, SIZE, f);
    return rc_save_close(f, p) == 0 && lv_slot(to, NULL, 0);
}
int lv_delete(int slot) {
    char p[1100];
    slot_path(p, sizeof p, slot);
    remove(p);
    FILE *f = fopen(p, "rb");
    if (f) fclose(f);
    return !f;
}

/* From inside a call of the program to Windows: its registers are put back. */
void lv_call(uint32_t fn, uint32_t a, uint32_t b) {
    uint32_t arg[2] = { a, b }, r[8] = { eax, ebx, ecx, edx, esi, edi, ebp, x86_fn };
    rc_callback(fn, 2, arg);
    eax = r[0]; ebx = r[1]; ecx = r[2]; edx = r[3]; esi = r[4]; edi = r[5]; ebp = r[6]; x86_fn = r[7];
}

int lv_save(int slot) {
    if (!lv_can_save()) return 0;
    lv_call(0x4049b0, (uint32_t)slot, 0);
    return lv_slot(slot, NULL, 0);
}

void lv_load(int slot) { if (lv_can_load() && lv_slot(slot, NULL, 0)) s_load = slot; }

/* The program waits for the player: a right click brings it to 0x401db0, a click on the title's first line
 * to 0x40b480. */
void lv_poll(void) {
    static uint32_t last;
    if (!s_load || rc_ticks() - last < 150) return;
    last = rc_ticks();
    if (mode() == 4) rc_press(2, -1, 0);
    else if (mode() == 0) rc_press(1, 0xf0 + 20, 0x104 + 12);
}

static int restore(void) {
    uint32_t a = (uint32_t)s_load, one = 1;
    s_load = 0;
    play_forget();
    if ((rc_callback(0x4048d0, 1, &a) & 0xffff) != 1) { ov_notice("ロードできませんでした"); return 0; }
    rc_callback(0x40aed0, 0, NULL);
    rc_callback(0x40b240, 0, NULL);
    rc_callback(0x40b310, 0, NULL);
    rc_callback(0x40e800, 1, &one);
    WR(0x41947e, 2, 0x10); WR(0x419480, 2, 0x0a);   /* where 0x401db0 leaves the text */
    return 1;
}

int rc_hook(uint32_t fn) {
    uint32_t r[4] = { ebx, esi, edi, ebp };
    int done = 0;
    if (fn == 0x40e7a0) {
        static int log = -1;
        if (log < 0) log = getenv("RC_MSGLOG") != NULL;
        if (log) {   /* RC_MSGLOG=1 (testing): the scenario, the place in it and a sum of the state, at the start of every message */
            uint32_t sum = 0;
            for (uint32_t i = 0; i < SIZE; i++) sum = sum * 31 + RD(0x4193c0 + i, 1);
            fprintf(stderr, "[msg] scn %u at %u state %08x\n", (unsigned)RD(0x4193ea, 1), (unsigned)RD(0x41947c, 2), (unsigned)sum);
        }
        s_noted = 1;
        return 0;
    }
    if (!s_load && play_hook(fn)) done = 1;
    else
    if (fn == 0x40b480) {
        s_noted = 0;
        if (s_load && mode() == 1) {
            WR(0x419463, 1, 0);
            WR(MODE, 2, 4);     /* not 1: it does not begin at the beginning */
            if (!restore()) WR(MODE, 2, 1);
        }
    } else if (s_load && mode() == 4 && RD(LEAVE, 2) == 0 && restore()) {
        WR(LEAVE, 2, 2);
        done = 1;
    }
    ebx = r[0]; esi = r[1]; edi = r[2]; ebp = r[3];
    if (done) eax = 1;
    x86_fn = fn;
    return done;
}
#else
typedef int lvnsx_save_unused;
#endif
