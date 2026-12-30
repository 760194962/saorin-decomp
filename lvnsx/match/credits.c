/* Credits, continue, save and music screens; choices; the sound dialog */
#include "match.h"
#include "state.h"

typedef struct { BYTE r, g, b, f; } Pal;

extern State   g_kept, g_keep_b;
extern WORD    g_mode, g_msg_end, g_music_on, g_se_on, g_skip_on;
extern BYTE    g_slot, g_pal_shown, g_save_valid;
extern Pal     g_pal_target[16];
extern HGLOBAL g_scn_event, g_scn_text;
extern BYTE    g_credits_text[], g_credits_bg[], g_save_title[], g_save_done[];
extern BYTE    g_music_title[], g_music_now[], g_music_pick[], g_music_by[], g_music_tracks[];
extern BYTE   *g_slot_items[], *g_resume_items[], *g_save_items[], *g_music_items[], *g_save_ask[];
extern BYTE    g_on_flags[], g_save_flags[], g_music_flags[];
BYTE *script_run(short x, short y, BYTE *text, int col, int a, int b, int c);
short menu_run(BYTE **items, short n, BYTE *flags, int def, int a, int b);
BYTE  ask_yesno(BYTE *text);
void  pal_undim(void), pal_dim(void), pal_black(void), pal_apply(void), fade_out(int speed);
void  pal_fade_out(short n), pal_fade_in(short n);
void  wait_ticks(short n), wait_since(DWORD t, short n), wait_confirm(void);
DWORD tick_now(void);
void  cd_pause_mark(void), cd_stop(void), cd_fade_out(void), cd_play_once(BYTE n);
void  screen_clear_front(HGLOBAL h), buffer_clear(HGLOBAL h), buffer_copy(HGLOBAL dst, HGLOBAL src);
void  bg_load(BYTE no), vis_load(WORD no), present_all(RECT *r);
void  trans_in(short n), trans_out(short n);
short save_read(WORD n);
void  save_write(WORD n);
void  flags_keep(void), state_return(short fade), state_keep_b(void);
void  scn_load(BYTE no, BYTE start), event_run(void);
void  bgm_line_show(WORD n, WORD y);
void  log_add(BYTE msg);
void *mem_wire(HGLOBAL h);
void  mem_unwire(HGLOBAL h);

// FUNCTION 0x409F70
void credits(WORD track)
{
    extern int q_2,q_1;
    short i;
    BYTE *p;
    DWORD t;

    g_mode = 6;
    g_skip = 0;
    if (g_pal_shown == 3)
        pal_undim();
    wait_ticks(120);
    pal_fade_out(2);
    cd_pause_mark();
    cd_fade_out();
    wait_ticks(60);
    cd_play_once((BYTE)track);
    pal_black();
    screen_clear_front(g_front_buffer);
    buffer_clear(g_back_buffer);
    p = g_credits_text;
    t = tick_now();
    for (i = 0; i < 13; i++) {
        bg_load(g_credits_bg[i]);
        buffer_copy(g_front_buffer, g_back_buffer);
        present_all(0);
        wait_since(t, 120);
        t = tick_now();
        pal_fade_in(1);
        wait_since(t, 240);
        t = tick_now();
        pal_dim();
        wait_since(t, 80);
        t = tick_now();
        while (*p != 0xAF) {
            p = script_run(160, 150, p, 15, 0, 0, 0);
            present_all(&g_dirty_rect);
        }
        p++;
        if (i == 12)
            break;
        wait_since(t, 520);
        t = tick_now();
        fade_out(1);
    }
    wait_confirm();
    fade_out(1);
    wait_ticks(80);
    screen_clear_front(g_front_buffer);
    buffer_clear(g_back_buffer);
    cd_pause_mark();
    cd_fade_out();
}
