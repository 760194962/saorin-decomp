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

// FUNCTION 0x401330
void pal_dim(void)
{
    short i, j;
    DWORD t;

    if (g_pal_shown == 1 || g_pal_shown == 2) {
        g_pal_now[15].r = g_pal_target[15].r;
        g_pal_now[15].g = g_pal_target[15].g;
        g_pal_now[15].b = g_pal_target[15].b;
        if (g_skip) {
            pal_mix_text(g_fade_steps * 10 / 15, 0);
        } else {
            for (i = g_fade_steps * 15 / 15; i >= g_fade_steps * 10 / 15; i--) {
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
        g_pal_shown = 3;
    }
}

extern int ctx_pal_undim_0,ctx_pal_undim_1,ctx_pal_undim_2,ctx_pal_undim_3,ctx_pal_undim_4,ctx_pal_undim_5,ctx_pal_undim_6,ctx_pal_undim_7,ctx_pal_undim_8,ctx_pal_undim_9,ctx_pal_undim_10,ctx_pal_undim_11,ctx_pal_undim_12,ctx_pal_undim_13,ctx_pal_undim_14,ctx_pal_undim_15,ctx_pal_undim_16,ctx_pal_undim_17,ctx_pal_undim_18;

// FUNCTION 0x4014A0
void pal_undim(void)
{
    short i, j;
    DWORD t;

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

extern int ctx_pal_mix_text_0,ctx_pal_mix_text_1;
