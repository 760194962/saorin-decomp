/* Scenario loader and going back to a saved place */
#include "match.h"
#include "state.h"

extern State   g_kept;
extern WORD    g_can_skip, g_msg_end;
extern HGLOBAL g_scn_event, g_scn_text, g_chr_image[8], g_bg_image;
extern int     g_cd_mode;
extern BYTE    g_scn_first;

void    str_format(char *out, char *fmt, ...);
HGLOBAL pak_load(char *name, DWORD *size);
HGLOBAL lzss_decode_alloc(void *p, char *tag);
int     mem_free(HGLOBAL h);
void    cd_pause_mark(void), cd_stop2(void), cd_play(BYTE n);
void    se_stop(void), se_free(void), se_load(BYTE n), se_play(WORD loops, WORD param);
void    scn_vars_init(void);
void    scn_load(BYTE no, BYTE start);
void    trans_out(short n), trans_in(short n);
void    buffer_clear(HGLOBAL h), screen_clear_front(HGLOBAL h);
void    bg_load(BYTE no), vis_load(WORD no), cg_load(WORD no);
void    chr_load(BYTE no);
short   chr_draw(BYTE pos, BYTE no);
void    pal_save(void), pal_dim(void), state_keep_b(void), input_clear(void), wait_ticks(short n);

// FUNCTION 0x401BC0
void scn_load(BYTE no, BYTE start)
{
    char    name[32];
    DWORD   size;
    HGLOBAL h;
    BYTE   *p;
    WORD    end;
    HMENU   menu;

    if (g_state.flags[11 + (no >> 3)] & (1 << (no & 7))) {
        menu = GetMenu(g_hwnd);
        EnableMenuItem(menu, 0x9C5E, MF_ENABLED);
        DrawMenuBar(g_hwnd);
        g_can_skip = 1;
    } else {
        menu = GetMenu(g_hwnd);
        EnableMenuItem(menu, 0x9C5E, MF_GRAYED | MF_DISABLED);
        DrawMenuBar(g_hwnd);
        g_skip = g_can_skip = 0;
    }
    if (g_state.scn_no != 0xFF)
        g_state.flags[11 + (g_state.scn_no >> 3)] |= 1 << (g_state.scn_no & 7);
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
        memset(g_state.flags, 0, 8);
        if (g_cd_mode != 1)
            cd_stop2();
        g_state.a44 = ((WORD *)mem_lock(g_scn_event))[1];
        mem_unlock(g_scn_event);
        end = g_msg_end;
        scn_vars_init();
        g_state.flags[8] = 1;
        g_msg_end = end;
    }
}

// FUNCTION 0x40E800
void state_return(short fade)
{
    short i;

    cd_pause_mark();
    if (fade)
        trans_out(6);
    cd_stop2();
    buffer_clear(g_back_buffer);
    screen_clear_front(g_front_buffer);
    se_stop();
    se_free();
    handle_free(&g_bg_image);
    memcpy(g_state.flags, g_kept.flags, 90);
    g_state.log_count = g_kept.log_count;
    g_state.a176 = g_kept.a176;
    for (i = 0; i < 2000; i++) {
        g_state.log[i].scn = g_kept.log[i].scn;
        g_state.log[i].msg = g_kept.log[i].msg;
    }
    g_state.scn_no = 0xFF;
    scn_load(g_kept.scn_no, 0);
    g_state.a44 = g_kept.a44;
    cd_play(g_kept.cd_no);
    if (g_kept.a54 != 0xFF) {
        bg_load(g_kept.bg_no);
    } else {
        g_state.bg_no = g_state.a54 = 0xFF;
        if (g_kept.a56 != 0xFF)
            vis_load(g_kept.a56);
        else if (g_kept.cg_no != 0xFF)
            cg_load(g_kept.cg_no);
    }
    if (g_state.chr_count) {
        for (i = 0; i < g_state.chr_count; i++)
            handle_free(&g_chr_image[i]);
        g_state.chr_count = 0;
    }
    for (i = 0; i < 3; i++) {
        if ((&g_kept.chr_r)[i] != 0xFF) {
            chr_load((&g_kept.chr_r)[i]);
            chr_draw(i, (&g_kept.chr_r)[i]);
        }
    }
    if (g_kept.se_no != 0xFF) {
        se_load(g_kept.se_no);
        if (g_kept.se_playing == 1)
            se_play(g_kept.se_loops, g_kept.se_param);
    } else {
        se_free();
    }
    pal_save();
    trans_in(0);
    state_keep_b();
    input_clear();
    wait_ticks(30);
    pal_dim();
}

