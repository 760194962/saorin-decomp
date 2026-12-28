#include <windows.h>

// SYMBOL 0x41342A sub_41342a
// SYMBOL 0x45A264 g_45a264
// SYMBOL 0x45AAF4 g_45aaf4
// SYMBOL 0x45ABB4 g_45abb4
// SYMBOL 0x45ABB8 g_45abb8
// SYMBOL 0x45AC80 g_45ac80

int sub_41342a();
extern int g_45a264;
extern int g_45aaf4;
extern int g_45abb4;
extern int g_45abb8;
extern int g_45ac80;

// FUNCTION 0x411342
int sub_411342(void)
{
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int g;
    int p;

    if (!g_45abb8) {
        return;
    }
    p = g_45a264;
    if (!g_45ac80) {
        g = 1;
        b = 16;
        d = 272;
        c = 208;
        f = 432;
    } else {
        g = 2;
        b = 16;
        d = 80;
        c = 208;
        f = 432;
    }
    if ((unsigned)*(int *)p > g) {
        a = *(int *)(p + g * 4 + 4);
        e = (unsigned)a / 2 * 2 + g_45a264;
        sub_41342a(b, d, e, 0, 0, g_45aaf4, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
    if (g_45abb4 == 1 && (unsigned)*(int *)p > 17) {
        a = *(int *)(p + 72);
        e = (unsigned)a / 2 * 2 + g_45a264;
        sub_41342a(c, f, e, 0, 0, g_45aaf4, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
}
