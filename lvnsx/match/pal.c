#include "match.h"

typedef struct { BYTE r, g, b, f; } Pal;

extern Pal      g_pal_target[32], g_pal_now[32], g_pal_saved[32];
extern HPALETTE g_hpal;
extern WORD     g_bpp;
extern BYTE     g_pal_shown;

void present_all(int now);
void trans_a(void);
void trans_b(void);

void pal_copy(Pal *d, Pal *s);

// FUNCTION 0x401AD0
void pal_apply(void)
{
    pal_copy(g_pal_now, g_pal_target);
    AnimatePalette(g_hpal, 0, 32, (PALETTEENTRY *)g_pal_now);
    if (g_bpp > 8)
        present_all(0);
    g_pal_shown = 1;
}

// FUNCTION 0x401B80
void pal_save(void)
{
    pal_copy(g_pal_saved, g_pal_target);
}

// FUNCTION 0x406C80
void trans_in_a(void)
{
    pal_apply();
    trans_a();
}

// FUNCTION 0x40BE00
void pal_copy(Pal *d, Pal *s)
{
    int i;

    for (i = 0; i < 16; i++) {
        d[i].r = s[i].r;
        d[i].g = s[i].g;
        d[i].b = s[i].b;
        d[i].f = s[i].f = 1;
    }
}

// FUNCTION 0x401BA0
void pal_restore(void)
{
    pal_copy(g_pal_target, g_pal_saved);
}

// FUNCTION 0x406C90
void trans_in_b(void)
{
    pal_apply();
    trans_b();
}

// FUNCTION 0x407140
void trans_in_a2(void)
{
    pal_apply();
    trans_a();
}
