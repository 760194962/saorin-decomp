#include <windows.h>

// SYMBOL 0x45A2D0 g_45a2d0
// SYMBOL 0x45A2D1 g_45a2d1
// SYMBOL 0x45A2D2 g_45a2d2
// SYMBOL 0x45A2D3 g_45a2d3
// SYMBOL 0x45AE70 g_45ae70
// SYMBOL 0x45AE71 g_45ae71
// SYMBOL 0x45AE72 g_45ae72
// SYMBOL 0x45AE73 g_45ae73
// SYMBOL 0x45C920 g_45c920

extern char g_45a2d0[];
extern char g_45a2d1[];
extern char g_45a2d2[];
extern char g_45a2d3[];
extern char g_45ae70[];
extern char g_45ae71[];
extern char g_45ae72[];
extern char g_45ae73[];
extern int g_45c920;

// FUNCTION 0x40F9BD
int sub_40f9bd(int a1, int a2)
{
    if ((a1 &= 255) && a1 != 255) {
        a1--;
        SetPaletteEntries(g_45c920, a1, 1, a2);
        g_45a2d0[a1 * 4] = *(char *)a2;
        g_45ae70[a1 * 4] = g_45a2d0[a1 * 4];
        g_45a2d1[a1 * 4] = *(char *)(a2 + 1);
        g_45ae71[a1 * 4] = g_45a2d1[a1 * 4];
        g_45a2d2[a1 * 4] = *(char *)(a2 + 2);
        g_45ae72[a1 * 4] = g_45a2d2[a1 * 4];
        g_45a2d3[a1 * 4] = *(char *)(a2 + 3);
        g_45ae73[a1 * 4] = g_45a2d3[a1 * 4];
    }
}
