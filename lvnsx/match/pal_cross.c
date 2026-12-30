#include "match.h"

typedef struct { BYTE r, g, b, f; } Pal;

extern Pal      g_pal_target[], g_pal_now[];
extern HPALETTE g_hpal;
extern WORD     g_bpp, g_skip, g_fade_steps;
extern BYTE     g_pal_shown;

void  pal_copy(Pal *d, Pal *s);
void  pal_apply(void);
DWORD tick_now(void);
void  present_all(RECT *r);
void  wait_since(DWORD t0, short n);

#define MIX(c)                                                          \
    v = (to[i].c * k + from[i].c * n) / g_fade_steps;  \
    if (g_pal_shown == 3)                                               \
        v = (BYTE)v * 10 / 15;                                          \
    g_pal_now[i].c = v;

/* Shows the 15 colours changing from `from` to `to`, `wait` ticks a step; dimmed when the screen is dimmed for text */
// FUNCTION 0x401000
void pal_cross(Pal *from, Pal *to, BYTE wait)
{
    int   n, i, v, k;
    DWORD t0;

    if (g_skip) {
        pal_copy(g_pal_target, to);
        pal_apply();
        return;
    }
    for (n = g_fade_steps; n >= 0; n--) {
        t0 = tick_now();
        k = g_fade_steps - n;
        for (i = 0; i < 15; i++) {
            MIX(r)
            MIX(g)
            MIX(b)
        }
        g_pal_now[15].r = g_pal_now[15].g = g_pal_now[15].b = 0xFF;
        AnimatePalette(g_hpal, 0, 32, (PALETTEENTRY *)g_pal_now);
        if (g_bpp > 8)
            present_all(0);
        wait_since(t0, wait);
    }
}
