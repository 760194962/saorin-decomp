/* The three animations a scenario can show: two of a claw, one of blood */
#include "match.h"

extern WORD g_fade_steps;

void    trans_cut(void), bg_free(void), pal_apply(void), pal_dim(void);
void    fade_out(int speed);
void    screen_clear_front(HGLOBAL h);
void    se_load(BYTE n);
void    se_play(WORD loops, WORD param);
void    se_fade_out(void), se_free(void);
DWORD   tick_now(void);
void    str_format(char *out, char *fmt, ...);
HGLOBAL pak_load(char *name, DWORD *size);
int     lfg_draw(HGLOBAL dst, HGLOBAL src, short x, short y);
void    wait_since(DWORD t, short n);
void    wait_ticks(short n);
void    present_all(RECT *r);
void    pal_fade_out(short n);
void    bg_load(BYTE no);
void    pal_mix_text(short a, short b);
void    rect_fill(HGLOBAL dib, short x0, short y0, short x1, short y1, WORD col);

/* CLAW01W-CLAW04W with sound 18, then a black screen */
// FUNCTION 0x40C730
void effect_claw(void)
{
    char    name[80];
    DWORD   size, t;
    HGLOBAL h;
    short   i;

    trans_cut();
    fade_out(3);
    bg_free();
    screen_clear_front(g_front_buffer);
    se_load(18);
    se_play(1, 0);
    for (i = 0; i < 4; i++) {
        t = tick_now();
        str_format(name, "CLAW%02dW.LFG", i + 1);
        h = pak_load(name, &size);
        lfg_draw(g_front_buffer, h, 0, 0);
        handle_free(&h);
        pal_apply();
        wait_since(t, 2);
        present_all(0);
    }
    pal_fade_out(1);
    se_fade_out();
    se_free();
    bg_load(0);
    screen_clear_front(g_front_buffer);
    pal_mix_text(g_fade_steps, 0);
}

/* BLDW0-BLDW3, then background 40 for a second, dimmed */
// FUNCTION 0x40C830
void effect_blood(void)
{
    char    name[80];
    DWORD   size, t;
    HGLOBAL h;
    short   i;

    trans_cut();
    fade_out(3);
    bg_free();
    screen_clear_front(g_front_buffer);
    for (i = 0; i < 4; i++) {
        t = tick_now();
        str_format(name, "BLDW%1d.LFG", i);
        h = pak_load(name, &size);
        lfg_draw(g_front_buffer, h, 0, 0);
        handle_free(&h);
        pal_apply();
        wait_since(t, 2);
        present_all(0);
    }
    t = tick_now();
    bg_load(40);
    trans_cut();
    wait_since(t, 60);
    pal_dim();
}

/* CLAW05W-CLAW11W, a screen filled with colour 1 for a second, then black */
// FUNCTION 0x40C900
void effect_claw2(void)
{
    char    name[80];
    DWORD   size, t;
    HGLOBAL h;
    short   i;

    trans_cut();
    fade_out(3);
    bg_free();
    screen_clear_front(g_front_buffer);
    for (i = 0; i < 7; i++) {
        t = tick_now();
        str_format(name, "CLAW%02dW.LFG", i + 5);
        h = pak_load(name, &size);
        lfg_draw(g_front_buffer, h, 0, 0);
        handle_free(&h);
        pal_apply();
        wait_since(t, 2);
        present_all(0);
    }
    t = tick_now();
    rect_fill(g_front_buffer, 0, 0, 639, 399, 1);
    wait_since(t, 3);
    present_all(0);
    wait_ticks(60);
    pal_fade_out(3);
    bg_load(0);
    screen_clear_front(g_front_buffer);
    pal_mix_text(g_fade_steps, 0);
}
