/* Scenario loader and going back to a saved place */
#include "match.h"
#include "state.h"

extern State   g_kept;
extern WORD    g_can_skip, g_msg_end;
extern HGLOBAL g_scn_event, g_scn_text, g_chr_image[8], g_bg_image[1];
extern int     g_cd_mode;
extern BYTE    g_scn_first;
void    str_format(char *out, char *fmt, ...);
HGLOBAL pak_load(char *name, DWORD *size);
HGLOBAL lzss_decode_alloc(void *p, char *tag);
int     mem_free(HGLOBAL h);
void    cd_pause_mark(void), cd_fade_out(void), cd_play(BYTE n);
void    se_stop(void), se_free(void), se_load(BYTE n), se_play(WORD loops, WORD param);
void    event_run(void);
void    scn_load(BYTE no, BYTE start);
void    trans_out(short n), trans_in(short n);
void    buffer_clear(HGLOBAL h), screen_clear_front(HGLOBAL h);
void    bg_load(BYTE no), vis_load(WORD no), cg_load(WORD no);
void    chr_load(BYTE no);
short   chr_draw(BYTE pos, BYTE no);
void    pal_save(void), pal_dim(void), state_keep_b(void), input_clear(void), wait_ticks(short n);

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8,p_9,p_10,p_11,p_12,p_13,p_14,p_15,p_16,p_17,p_18,p_19,p_20,p_21,p_22,p_23,p_24,p_25;
// FUNCTION 0x401BC0
void scn_load(BYTE no, BYTE start)
{
    extern int q_5,q_4,q_3,q_2,q_1;
    HGLOBAL h;
    extern int q_6;
    WORD end;
    DWORD size;
    extern int q_11,q_10,q_9,q_8,q_7;
    HMENU menu;
    char name[32];
    extern int q_13,q_12;
    BYTE *p;

    if (g_state.flags[40 + (no >> 3)] & (1 << (no & 7))) {
        menu = GetMenu(g_hwnd);
        EnableMenuItem(menu, 0x9C5E, MF_ENABLED);
        DrawMenuBar(g_hwnd);
    } else {
        menu = GetMenu(g_hwnd);
        EnableMenuItem(menu, 0x9C5E, MF_GRAYED | MF_DISABLED);
        DrawMenuBar(g_hwnd);
        g_skip = 0;
    }
    g_can_skip = 1;
    if (g_state.scn_no != 0xFF)
        g_state.flags[40 + (g_state.scn_no >> 3)] |= 1 << (g_state.scn_no & 7);
    if (g_state.scn_no != no) {
        handle_free(&g_scn_event);
        handle_free(&g_scn_text);
        str_format(name, "%03d.SCN", no);
        h = pak_load(name, &size);
        p = mem_lock(h);
        g_scn_event = lzss_decode_alloc(p + (((WORD *)p)[0] << 4), "EVENT DATA");
        g_scn_text = lzss_decode_alloc(p + (((WORD *)p)[1] << 4), "MESSAGE DATA");
        mem_unlock(h);
        mem_free(h);
        g_state.scn_no = no;
    }
    if (start) {
        g_scn_first = 0;
        if (g_cd_mode != 1)
            cd_fade_out();
        g_state.a44 = ((WORD *)mem_lock(g_scn_event))[1];
        mem_unlock(g_scn_event);
        end = g_msg_end;
        event_run();
        g_state.flags[101] = 1;
        g_msg_end = end;
    }
}
