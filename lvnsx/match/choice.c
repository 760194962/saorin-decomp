/* Credits, continue, save and music screens; choices; the sound dialog */
#include "match.h"
#include "state.h"

typedef struct { BYTE r, g, b, f; } Pal;

BYTE *script_run(short x, short y, BYTE *text, WORD col, WORD a, short b, short c);
short menu_run(BYTE **items, short n, BYTE *flags, short def, WORD a, WORD b);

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
void  scn_load(BYTE no, BYTE start), scn_vars_init(void);
void  cd_pause_mark(void), cd_stop(void), cd_stop2(void), cd_play_once(BYTE n);
void  log_add(BYTE msg);
BYTE  ask_yesno(BYTE *text);
extern BYTE    g_music_title[], g_music_now[], g_music_pick[], g_music_by[], g_music_tracks[];
void  pal_undim(void), pal_dim(void), pal_black(void), pal_apply(void), fade_out(void);

extern int ctx_choice_0,ctx_choice_1,ctx_choice_2,ctx_choice_3,ctx_choice_4,ctx_choice_5,ctx_choice_6,ctx_choice_7,ctx_choice_8,ctx_choice_9,ctx_choice_10,ctx_choice_11,ctx_choice_12,ctx_choice_13,ctx_choice_14,ctx_choice_15,ctx_choice_16,ctx_choice_17,ctx_choice_18,ctx_choice_19,ctx_choice_20,ctx_choice_21,ctx_choice_22,ctx_choice_23,ctx_choice_24,ctx_choice_25,ctx_choice_26,ctx_choice_27,ctx_choice_28,ctx_choice_29,ctx_choice_30,ctx_choice_31,ctx_choice_32,ctx_choice_33,ctx_choice_34,ctx_choice_35,ctx_choice_36,ctx_choice_37,ctx_choice_38,ctx_choice_39;
// FUNCTION 0x40EA00
BYTE *choice(BYTE *p)
{
    BYTE no[12];
    extern int choice_pad1;
    BYTE *scn;
    extern int choice_pad6,choice_pad5,choice_pad4,choice_pad3,choice_pad2;
    WORD w;
    extern int choice_pad11,choice_pad10,choice_pad9,choice_pad8,choice_pad7;
    short n;
    extern int choice_pad16,choice_pad15,choice_pad14,choice_pad13,choice_pad12;
    short i;
    BYTE valid;
    extern int choice_pad17;
    BYTE *items[12];
    extern int choice_pad22,choice_pad21,choice_pad20,choice_pad19,choice_pad18;
    short j;
    extern int choice_pad23;
    BYTE flags[12];
    extern int choice_pad25,choice_pad24;
    BYTE text;
    BYTE *s;
    extern int choice_pad27,choice_pad26;
    short off[12];
    extern int choice_pad28;
    short r;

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
    r = g_state.flags[61] = (BYTE)menu_run(items, n, flags, -1, 0, 1);
    g_save_valid = valid;
    mem_unwire(g_scn_text);
    g_skip = 0;
    if (g_msg_end)
        return 0;
    log_add(no[r]);
    return p + off[r];
}
