#include "match.h"

typedef struct { BYTE r, g, b, f; } Pal;

extern Pal      g_pal_now[32];
extern HPALETTE g_hpal;
extern BYTE g_pal_shown;
extern WORD g_fade_steps, g_bpp;
void  pal_apply(void);
void  pal_mix(short a, short b);
void  present_all(int now);
DWORD tick_now(void);
void  wait_since(DWORD t, short n);
void  pal_black(void);

// FUNCTION 0x401900
void pal_fade_in(short n)
{
    short i;
    DWORD t;

    if (g_pal_shown == 1)
        return;
    if (g_skip) {
        pal_apply();
        g_pal_shown = 1;
        return;
    }
    for (i = 0; i <= g_fade_steps; i++) {
        t = tick_now();
        pal_mix(i, 0);
        wait_since(t, n);
    }
    g_pal_shown = 1;
}
