#include "match.h"

typedef struct { BYTE r, g, b, f; } Pal;

/* The 18 frames of the opening's first animation; 1 if a key ended it */

extern Pal g_pal_target[];
void    screen_clear_front(HGLOBAL h);
void    str_format(char *out, char *fmt, ...);
HGLOBAL pak_load(char *name, DWORD *size);
void    pal_apply(void), pal_black(void);
DWORD   tick_now(void);
int     lfg_draw(HGLOBAL dst, HGLOBAL src, short x, short y);
void    present_all(RECT *r);
short   wait_since_key(DWORD t, short n);

extern int p_0,p_1;
// FUNCTION 0x40CB40
short opening_key(void)
{
    extern int q_1;
    HGLOBAL img[18];
    extern int q_6,q_5,q_4,q_3,q_2;
    short hit;
    DWORD t;
    extern int q_7;
    short i;
    extern int q_12,q_11,q_10,q_9,q_8;
    char name[80];
    DWORD size;

    screen_clear_front(g_front_buffer);
    for (i = 0; i < 18; i++) {
        str_format(name, "OP_S%02d.LFG", i);
        img[i] = pak_load(name, &size);
    }
    g_pal_target[1].r = 0x40;
    g_pal_target[1].g = 0x30;
    g_pal_target[1].b = 0xD0;
    pal_apply();
    for (i = 0; i < 18; i++) {
        t = tick_now();
        lfg_draw(g_front_buffer, img[i], 0, 160);
        g_pal_target[1].r = 0x40;
        g_pal_target[1].g = 0x30;
        g_pal_target[1].b = 0xD0;
        present_all(&g_dirty_rect);
        hit = wait_since_key(t, 12);
        if (hit)
            break;
    }
    pal_black();
    for (i = 0; i < 18; i++)
        handle_free(&img[i]);
    return hit;
}
