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

void    effect_start(BYTE no, int a);

// FUNCTION 0x40E800
void state_return(short fade)
{
    short i, j;

    cd_pause_mark();
    if (fade)
        trans_out(6);
    cd_fade_out();
    buffer_clear(g_back_buffer);
    screen_clear_front(g_front_buffer);
    se_stop();
    se_free();
    handle_free(&g_bg_image[0]);
    memcpy(g_state.flags, g_kept.flags, 128);
    g_state.log_count = g_kept.log_count;
    g_state.a176 = g_kept.a176;
    for (i = 0; i < 2000; i++) {
        g_state.log[i].scn = g_kept.log[i].scn;
        g_state.log[i].msg = g_kept.log[i].msg;
    }
    g_state.scn_no = g_state.bg_no = g_state.a54 = 0xFF;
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
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 3; i++) {
            if ((&g_kept.chr2_r)[i] == (BYTE)j && (&g_kept.chr_r)[i] != 0xFF)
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
    if (g_kept.effect_no)
        effect_start(g_kept.effect_no, 0);
    trans_in(0);
    state_keep_b();
    input_clear();
    wait_ticks(30);
    pal_dim();
}

