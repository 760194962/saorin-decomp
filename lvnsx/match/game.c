#include "match.h"
#include "state.h"
#include <string.h>

extern BYTE    g_save_valid;
extern WORD    g_mode, g_msg_end;
extern HGLOBAL g_scn_event;
extern HWND    g_hwnd;
extern BYTE   *g_title_items[];
extern BYTE    g_title_flags[];

short menu_run(BYTE **items, short n, BYTE *flags, short def, WORD a, WORD b, WORD c);
void  trans_out(BYTE n);
void  pal_apply(void);
void  scn_load(BYTE n, WORD first);
void  pal_fade_in(short n), pal_fade_out(short n);
void  event_run(void);
extern WORD g_41C7C8;
extern BYTE g_4192D4;
void    buffer_clear(HGLOBAL h), screen_clear_front(HGLOBAL h), buffer_copy(HGLOBAL d, HGLOBAL s);
void    pal_black(void), pal_dim(void), leaf_logo(void), wait_confirm(void), cd_stop(void), cd_fade_out(void);
void    bg_free(void), se_stop(void), se_free(void), cd_pause_mark(void), trans_cut(void);
short   opening_movie(void);
HGLOBAL pak_load(char *name, DWORD *size);
int     lfg_draw(HGLOBAL dst, HGLOBAL src, short x, short y);
void    present_all(RECT *r);
char    ret_zero(void);
void    game_exit(char *msg);
void    scn_free(BYTE n);
short   game_run(void);
short   title_menu(short def);

/* Closes the gaps in the order the three characters are drawn in, so that it runs 0, 1, 2 */
// FUNCTION 0x407B70
void chr_order_pack(void)
{
    DWORD i, k, n, hit;

    n = 0;
    for (i = 0; i < 3; i++)
        if ((&g_state.chr2_r)[i] != 0xFF)
            n++;
    if (n == 0)
        return;
    for (k = 0; n > k; k++) {
        for (;;) {
            hit = 0;
            for (i = 0; i < 3; i++)
                if ((&g_state.chr2_r)[i] == (BYTE)k)
                    hit++;
            if (hit)
                break;
            for (i = 0; i < 3; i++)
                if ((&g_state.chr2_r)[i] > (BYTE)k && (&g_state.chr2_r)[i] != 0xFF)
                    (&g_state.chr2_r)[i]--;
        }
    }
}

/* Runs the story: from the beginning when g_mode is 1, else from the state that was loaded */
// FUNCTION 0x40B480
short game_run(void)
{
    HMENU menu;

    if (g_mode == 1) {
        g_save_valid = 0;
        memset(g_state.flags, 0, 128);
        g_state.log_count = 0;
        g_state.a176 = 0;
        g_state.effect_no = 0;
        g_state.cd_no = 0xFF;
        trans_out(0);
        pal_apply();
        g_state.log_count = 0;
        g_state.flags[103] = 0;
        g_state.scn_no = 0xFF;
        scn_load(0, 1);
        g_state.a44 = ((WORD *)mem_lock(g_scn_event))[2];
        mem_unlock(g_scn_event);
        pal_fade_in(1);
    }
    while (g_msg_end != 1) {
        g_mode = 4;
        g_msg_end = 0;
        event_run();
    }
    menu = GetMenu(g_hwnd);
    EnableMenuItem(menu, 0x9C5E, MF_GRAYED | MF_DISABLED);
    DrawMenuBar(g_hwnd);
    pal_fade_out(1);
    return 0;
}

/* The two entries of the title screen */
// FUNCTION 0x4106D0
short title_menu(short def)
{
    g_state.menu_x = 240;
    g_state.menu_y = 260;
    return menu_run(g_title_items, 2, g_title_flags, def, 0, 0, 1);
}

/* Logo, opening, then for ever: title picture, the two-entry menu, and the story or the end of the program */
// FUNCTION 0x410710
void game_main(void)
{
    short   cur;
    DWORD   size;
    HGLOBAL h;
    WORD    ready;

    g_mode = 3;
    g_skip = 0;
    g_41C7C8 = 4;
    g_state.scn_no = 0xFF;
    buffer_clear(g_front_buffer);
    buffer_clear(g_back_buffer);
    pal_black();
    cur = 0;
    leaf_logo();
    ready = opening_movie();
    g_mode = 0;
    g_skip = 0;
    while (1) {
        g_41C7C8 = 4;
        if (!ready) {
            ready = 1;
            pal_black();
            buffer_clear(g_back_buffer);
            h = pak_load("TITLE0.LFG", &size);
            lfg_draw(g_back_buffer, h, 0, 0);
            handle_free(&h);
            h = pak_load("TITLE.LFG", &size);
            lfg_draw(g_back_buffer, h, 0, 0);
            handle_free(&h);
            buffer_copy(g_front_buffer, g_back_buffer);
            present_all(0);
            pal_fade_in(2);
            wait_confirm();
            pal_dim();
        }
        cur = title_menu(cur);
        g_4192D4 = ret_zero();
        if (cur == 1) {
            trans_out(5);
            cd_stop();
            screen_clear_front(g_front_buffer);
            game_exit(0);
        } else {
            trans_out(5);
            cd_fade_out();
            pal_black();
            g_mode = 1;
            g_skip = 0;
            g_msg_end = 0;
            ready = game_run();
            g_mode = 0;
            g_skip = 0;
            scn_free(0xFF);
            bg_free();
            se_stop();
            se_free();
            cd_pause_mark();
            cd_fade_out();
            if (!ready) {
                screen_clear_front(g_front_buffer);
                buffer_clear(g_back_buffer);
            } else {
                trans_cut();
            }
        }
    }
}
