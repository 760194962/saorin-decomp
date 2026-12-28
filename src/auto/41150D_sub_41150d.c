#include <windows.h>

// SYMBOL 0x41342A sub_41342a
// SYMBOL 0x43CFA0 g_43cfa0
// SYMBOL 0x43CFC0 g_43cfc0
// SYMBOL 0x45A264 g_45a264
// SYMBOL 0x45AAF4 g_45aaf4
// SYMBOL 0x45ABBC g_45abbc

int sub_41342a();
extern int g_43cfa0[];
extern int g_43cfc0[];
extern int g_45a264;
extern int g_45aaf4;
extern int g_45abbc;

// FUNCTION 0x41150D
int sub_41150d(int a1)
{
    int p;
    int a;
    int b;
    int c;

    if (!g_45abbc) {
        return;
    }
    p = g_45a264;
    for (b = 0; b < a1; b++) {
        if ((unsigned)*(int *)p > 0) {
            a = *(int *)(p + 4);
            c = (unsigned)a / 2 * 2 + g_45a264;
            sub_41342a(g_43cfa0[b], g_43cfc0[b], c, 0, 0, g_45aaf4, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
        }
    }
}
