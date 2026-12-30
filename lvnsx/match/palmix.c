#include "match.h"

typedef struct { BYTE r, g, b, f; } Pal;

extern Pal      g_pal_target[], g_pal_now[];
extern HPALETTE g_hpal;
extern WORD     g_bpp, g_fade_steps;

void present_all(RECT *r);

/* the text colour (15) stays as it is */
extern int ctx_pal_mix_0,ctx_pal_mix_1,ctx_pal_mix_2,ctx_pal_mix_3,ctx_pal_mix_4,ctx_pal_mix_5,ctx_pal_mix_6,ctx_pal_mix_7,ctx_pal_mix_8,ctx_pal_mix_9,ctx_pal_mix_10,ctx_pal_mix_11,ctx_pal_mix_12,ctx_pal_mix_13,ctx_pal_mix_14,ctx_pal_mix_15,ctx_pal_mix_16,ctx_pal_mix_17,ctx_pal_mix_18,ctx_pal_mix_19;
// FUNCTION 0x401710
void pal_mix(short a, short b)
{
    short i;
    int   v;

    for (i = 0; i < 16; i++) {
        v = g_pal_target[i].r * a / g_fade_steps;
        if (b)
            v += (255 - v) * b / g_fade_steps;
        g_pal_now[i].r = v;
        v = g_pal_target[i].g * a / g_fade_steps;
        if (b)
            v += (255 - v) * b / g_fade_steps;
        g_pal_now[i].g = v;
        v = g_pal_target[i].b * a / g_fade_steps;
        if (b)
            v += (255 - v) * b / g_fade_steps;
        g_pal_now[i].b = v;
    }
    AnimatePalette(g_hpal, 0, 32, (PALETTEENTRY *)g_pal_now);
    if (g_bpp > 8)
        present_all(0);
}

// FUNCTION 0x401810
void pal_mix_nopresent(short a, short b)
{
    short i;
    int   v;

    for (i = 0; i < 16; i++) {
        v = g_pal_target[i].r * a / g_fade_steps;
        if (b)
            v += (255 - v) * b / g_fade_steps;
        g_pal_now[i].r = v;
        v = g_pal_target[i].g * a / g_fade_steps;
        if (b)
            v += (255 - v) * b / g_fade_steps;
        g_pal_now[i].g = v;
        v = g_pal_target[i].b * a / g_fade_steps;
        if (b)
            v += (255 - v) * b / g_fade_steps;
        g_pal_now[i].b = v;
    }
    AnimatePalette(g_hpal, 0, 32, (PALETTEENTRY *)g_pal_now);
}
