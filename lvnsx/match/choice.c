/* Credits, continue, save and music screens; choices; the sound dialog */
#include "match.h"
#include "state.h"

typedef struct { BYTE r, g, b, f; } Pal;

BYTE *script_run(short x, short y, BYTE *text, WORD col, WORD a, short b, short c);
short menu_run(BYTE **items, short n, BYTE *flags, short def, WORD a, WORD b, WORD c);
void  wait_ticks(short n), wait_since(DWORD t, short n), wait_confirm(void);
void  bgm_line_show(WORD n, WORD y);
void  screen_clear_front(HGLOBAL h), buffer_clear(HGLOBAL h), buffer_copy(HGLOBAL dst, HGLOBAL src);
void  mem_unwire(HGLOBAL h);
extern BYTE    g_on_flags[], g_save_flags[], g_music_flags[];
extern BYTE    g_slot, g_pal_shown, g_save_valid;
extern BYTE    g_credits_text[], g_credits_bg[], g_save_title[], g_save_done[];
extern Pal     g_pal_target[16];
extern BYTE   *g_slot_items[], *g_resume_items[], *g_save_items[], *g_music_items[], *g_save_ask[];
extern HGLOBAL g_scn_event, g_scn_text;
DWORD tick_now(void);
extern State   g_kept, g_keep_b;
void  pal_fade_out(short n), pal_fade_in(short n);
extern WORD    g_mode, g_msg_end, g_music_on, g_se_on, g_skip_on;
void  save_write(WORD n);
void  flags_keep(void), state_return(short fade), state_keep_b(void);
void *mem_wire(HGLOBAL h);
void  bg_load(BYTE no), vis_load(WORD no), present_all(RECT *r);
short save_read(WORD n);
void  trans_in(short n), trans_out(short n);
void  scn_load(BYTE no, BYTE start), event_run(void);
void  cd_pause_mark(void), cd_stop(void), cd_fade_out(void), cd_play_once(BYTE n);
void  log_add(BYTE msg);
BYTE  ask_yesno(BYTE *text);
extern BYTE    g_music_title[], g_music_now[], g_music_pick[], g_music_by[], g_music_tracks[];
void  pal_undim(void), pal_dim(void), pal_black(void), pal_apply(void), fade_out(int);

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8,p_9,p_10,p_11,p_12,p_13,p_14,p_15,p_16,p_17,p_18,p_19,p_20,p_21,p_22,p_23,p_24,p_25,p_26,p_27,p_28,p_29,p_30,p_31,p_32,p_33,p_34,p_35,p_36,p_37,p_38,p_39,p_40,p_41;
// FUNCTION 0x40EA00
BYTE *choice(BYTE *p)
{
    extern int q_5,q_4,q_3,q_2,q_1;
    short n;
    extern int q_6;
    BYTE *s;
    extern int q_8,q_7;
    short i;
    BYTE valid;
    BYTE *scn;
    extern int q_13,q_12,q_11,q_10,q_9;
    WORD w;
    BYTE text;
    extern int q_15,q_14;
    BYTE *items[12];
    BYTE no[12];
    extern int q_17,q_16;
    short off[12];
    short r;
    short j;
    BYTE flags[12];

    text = *p++;
    n = *p++;
    if (n > 12)
        n = 12;
    for (i = 0; i < n; i++) {
        no[i] = *p++;
        off[i] = (char)*p++;
    }
    log_add(text);
    scn = mem_wire(g_scn_text);
    s = scn + *(WORD *)(scn + text * 2 + 2);
    script_run(16, 10, s, 15, 0, 1, 1);
    present_all(&g_dirty_rect);
    g_state.menu_y += 12;
    if (g_msg_end) {
        mem_unwire(g_scn_text);
        return 0;
    }
    for (j = 0; n > j; j++) {
        items[j] = scn + ((WORD *)scn)[no[j] + 1];
        flags[j] = 1;
    }
    valid = g_save_valid;
    g_save_valid = 0;
    g_skip = 0;
    r = g_state.flags[104] = (BYTE)menu_run(items, n, flags, -1, 0, 1, 1);
    g_save_valid = valid;
    mem_unwire(g_scn_text);
    g_skip = 0;
    if (g_msg_end)
        return 0;
    log_add(no[r]);
    return p + off[r];
}
