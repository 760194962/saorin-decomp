#include <windows.h>

// SYMBOL 0x41342A sub_41342a
// SYMBOL 0x43E2D8 g_43e2d8
// SYMBOL 0x43E308 g_43e308
// SYMBOL 0x43E338 g_43e338
// SYMBOL 0x45A240 g_45a240
// SYMBOL 0x45A6E0 g_45a6e0
// SYMBOL 0x45AAE0 g_45aae0
// SYMBOL 0x45AAE4 g_45aae4
// SYMBOL 0x45ACAC g_45acac

int sub_41342a();
extern int g_43e2d8[];
extern int g_43e308[];
extern int g_43e338[];
extern int g_45a240;
extern int g_45a6e0;
extern int g_45aae0;
extern int g_45aae4;
extern int g_45acac;

// FUNCTION 0x427293
int sub_427293(void)
{
    int p;
    int a;
    int b;
    int c;

    if (!g_45acac) {
        return;
    }
    c = *(int *)((char *)g_43e338 + (g_45aae0 * 20 + g_45aae4 * 4));
    p = g_45a6e0;
    b = g_45a6e0;
    if ((unsigned)*(int *)p > 72) {
        a = *(int *)(p + 292);
        b += a & -2;
        sub_41342a(g_43e2d8[c], g_43e308[c], b, 0, 0, g_45a240, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
}
