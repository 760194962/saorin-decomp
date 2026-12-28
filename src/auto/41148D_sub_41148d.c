#include <windows.h>

// SYMBOL 0x41342A sub_41342a
// SYMBOL 0x45A20C g_45a20c
// SYMBOL 0x45A264 g_45a264
// SYMBOL 0x45AAF4 g_45aaf4

int sub_41342a();
extern int g_45a20c;
extern int g_45a264;
extern int g_45aaf4;

// FUNCTION 0x41148D
int sub_41148d(void)
{
    int p;
    int a;
    int b;

    if (!g_45a20c) {
        return;
    }
    p = g_45a264;
    if ((unsigned)*(int *)p > 13) {
        a = *(int *)(p + 56);
        b = (unsigned)a / 2 * 2 + g_45a264;
        sub_41342a(16, 16, b, 0, 0, g_45aaf4, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
}
