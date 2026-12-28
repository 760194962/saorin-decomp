#include <windows.h>

// SYMBOL 0x41342A sub_41342a
// SYMBOL 0x45A264 g_45a264
// SYMBOL 0x45AAF4 g_45aaf4

int sub_41342a();
extern int g_45a264;
extern int g_45aaf4;

// FUNCTION 0x4112D1
int sub_4112d1(void)
{
    int p;
    int a;
    int b;

    p = g_45a264;
    if ((unsigned)*(int *)p > 3) {
        a = *(int *)(p + 16);
        b = (unsigned)a / 2 * 2 + g_45a264;
        sub_41342a(384, 16, b, 0, 0, g_45aaf4, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
}
