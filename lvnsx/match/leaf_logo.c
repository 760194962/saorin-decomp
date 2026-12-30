#include "match.h"

typedef struct { BYTE r, g, b, f; } Pal;

/* The Leaf logo: out of white, colours 5-13 running through the leaf, then closed from top and bottom */

extern Pal g_pal_target[16];
HGLOBAL pak_load(char *name, DWORD *size);
void    wait_since(DWORD t, short n);
void    present_all(RECT *r);
void    rect_fill(HGLOBAL dib, short x0, short y0, short x1, short y1, WORD col);
void    leaf_logo_cycle(Pal *p, short step);
void    pal_copy(Pal *dst, Pal *src);
DWORD   tick_now(void);
void    cd_play(BYTE n);
void    pal_black(void), pal_apply(void);
void    wait_ticks(short n);
void    pal_white_out(short n), pal_white_in(short n), pal_fade_out(short n);
int     lfg_draw(HGLOBAL dst, HGLOBAL src, short x, short y);

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8,p_9,p_10,p_11,p_12,p_13,p_14,p_15,p_16,p_17,p_18,p_19,p_20,p_21,p_22,p_23,p_24;
// FUNCTION 0x40B5F0
void leaf_logo(void)
{
    extern int q_5,q_4,q_3,q_2,q_1;
    HGLOBAL lfg;
    short d;
    extern int q_6;
    short i;
    short m;
    DWORD t0;
    extern int q_7;
    Pal save[16];
    extern int q_9,q_8;
    DWORD size;
    extern int q_11,q_10;
    short n;
    extern int q_12;
    short j;

    pal_black();
    lfg = pak_load("LEAF.LFG", &size);
    rect_fill(g_front_buffer, 0, 0, 639, 399, 15);
    lfg_draw(g_front_buffer, lfg, 0, 0);
    handle_free(&lfg);
    present_all(0);
    pal_copy(save, g_pal_target);
    for (i = 0; i < 16; i++)
        g_pal_target[i].b = g_pal_target[i].g = g_pal_target[i].r = 0;
    cd_play(0);
    pal_white_out(2);
    wait_ticks(30);
    pal_copy(g_pal_target, save);
    for (i = 5; i < 16; i++)
        g_pal_target[i].b = g_pal_target[i].g = g_pal_target[i].r = 255;
    pal_white_in(2);
    for (n = 0; n < 80; n++) {
        t0 = tick_now();
        if (n == 50)
            g_pal_target[14].b = g_pal_target[14].g = g_pal_target[14].r = 208;
        for (j = 5; j < 14; j++) {
            d = n + j - 20;
            if (d & 1)
                leaf_logo_cycle(&g_pal_target[j], (short)(d / 2));
        }
        pal_apply();
        wait_since(t0, 5);
    }
    for (m = 0; m < 120; m += 6) {
        t0 = tick_now();
        for (j = 0; j < 6; j++) {
            d = m - j * 5;
            if (d >= 0) {
                rect_fill(g_front_buffer, 0, d, 639, d, 0);
                rect_fill(g_front_buffer, 0, (short)(399 - d), 639, (short)(399 - d), 0);
            }
        }
        wait_since(t0, 1);
        present_all(0);
    }
    wait_ticks(90);
    pal_fade_out(2);
}
