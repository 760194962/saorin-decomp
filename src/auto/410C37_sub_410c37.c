#include <windows.h>

// SYMBOL 0x45A2D0 g_45a2d0
// SYMBOL 0x45A2D1 g_45a2d1
// SYMBOL 0x45A2D2 g_45a2d2
// SYMBOL 0x45A2D3 g_45a2d3

extern char g_45a2d0[];
extern char g_45a2d1[];
extern char g_45a2d2[];
extern char g_45a2d3[];

// FUNCTION 0x410C37
int sub_410c37(int a1, int a2)
{
    if (a2 && a2 != 255) {
        a2--;
        *(char *)a1 = g_45a2d0[a2 * 4];
        *(char *)(a1 + 1) = g_45a2d1[a2 * 4];
        *(char *)(a1 + 2) = g_45a2d2[a2 * 4];
        *(char *)(a1 + 3) = g_45a2d3[a2 * 4];
    }
}
