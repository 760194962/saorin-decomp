/* Text dimming: the picture at two thirds brightness while text is shown */
#include "match.h"

typedef struct { BYTE r, g, b, f; } Pal;

extern Pal      g_pal_target[], g_pal_now[];
extern HPALETTE g_hpal;
extern WORD     g_bpp, g_fade_steps;
extern BYTE     g_pal_shown;
void  present_all(RECT *r);
void  pal_apply(void);
DWORD tick_now(void);
void  wait_since(DWORD t, short n);
void  pal_mix_text(short a, short b);

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8,p_9,p_10;
// FUNCTION 0x4014A0
void pal_undim(void)
{
    short i;
    DWORD t;
    extern int q_1;
    short j;

    if (g_pal_shown == 3) {
        g_pal_now[15].r = g_pal_target[15].r;
        g_pal_now[15].g = g_pal_target[15].g;
        g_pal_now[15].b = g_pal_target[15].b;
        if (g_skip) {
            pal_apply();
        } else {
            for (i = g_fade_steps * 10 / 15; i <= g_fade_steps * 15 / 15; i++) {
                t = tick_now();
                for (j = 0; j < 15; j++) {
                    g_pal_now[j].r = g_pal_target[j].r * i / g_fade_steps;
                    g_pal_now[j].g = g_pal_target[j].g * i / g_fade_steps;
                    g_pal_now[j].b = g_pal_target[j].b * i / g_fade_steps;
                }
                AnimatePalette(g_hpal, 0, 32, (PALETTEENTRY *)g_pal_now);
                if (g_bpp > 8)
                    present_all(0);
                wait_since(t, 1);
            }
        }
        g_pal_shown = 1;
    }
}
