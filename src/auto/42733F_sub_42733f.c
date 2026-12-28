#include <windows.h>

// SYMBOL 0x41342A sub_41342a
// SYMBOL 0x43E2D8 g_43e2d8
// SYMBOL 0x43E308 g_43e308
// SYMBOL 0x45A240 g_45a240
// SYMBOL 0x45A6E0 g_45a6e0
// SYMBOL 0x45A71C g_45a71c
// SYMBOL 0x45ABC8 g_45abc8

int sub_41342a();
extern int g_43e2d8[];
extern int g_43e308[];
extern int g_45a240;
extern int g_45a6e0;
extern int g_45a71c;
extern int g_45abc8;

// FUNCTION 0x42733F
int sub_42733f(void)
{
    int p;
    int a;
    int b;

    if (!g_45abc8) {
        return;
    }
    if (g_45a71c > 11) {
        return;
    }
    if (g_45a71c < 11) {
        p = g_45a6e0;
        b = g_45a6e0;
        if ((unsigned)*(int *)p > 72) {
            a = *(int *)(p + 292);
            b += a & -2;
            sub_41342a(g_43e2d8[g_45a71c], g_43e308[g_45a71c], b, 0, 0, g_45a240, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
        }
    }
}
