#include <windows.h>

// SYMBOL 0x40F99A sub_40f99a
// SYMBOL 0x45A2D0 g_45a2d0
// SYMBOL 0x45A2D1 g_45a2d1
// SYMBOL 0x45A2D2 g_45a2d2
// SYMBOL 0x45A2D3 g_45a2d3
// SYMBOL 0x45AE70 g_45ae70
// SYMBOL 0x45AE71 g_45ae71
// SYMBOL 0x45AE72 g_45ae72
// SYMBOL 0x45AE73 g_45ae73

int sub_40f99a();
extern char g_45a2d0[];
extern char g_45a2d1[];
extern char g_45a2d2[];
extern char g_45a2d3[];
extern char g_45ae70[];
extern char g_45ae71[];
extern char g_45ae72[];
extern char g_45ae73[];

// FUNCTION 0x40F916
int sub_40f916(void)
{
    int p;

    for (p = 0; p < 256; p++) {
        g_45a2d0[p * 4] = g_45ae70[p * 4];
        g_45a2d1[p * 4] = g_45ae71[p * 4];
        g_45a2d2[p * 4] = g_45ae72[p * 4];
        g_45a2d3[p * 4] = g_45ae73[p * 4];
    }
    sub_40f99a();
}
