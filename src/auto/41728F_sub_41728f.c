#include <windows.h>

// SYMBOL 0x41342A sub_41342a
// SYMBOL 0x43D958 g_43d958
// SYMBOL 0x45A770 g_45a770
// SYMBOL 0x45A888 g_45a888
// SYMBOL 0x45AA90 g_45aa90

int sub_41342a();
extern int g_43d958;
extern int g_45a770;
extern int g_45a888;
extern int g_45aa90;

// FUNCTION 0x41728F
int sub_41728f(int a1)
{
    int a;
    int b;
    int c;
    int d;
    int p;

    if (!g_45a888) {
        return;
    }
    if (g_45a888 == 1) {
        d = 30;
    } else {
        d = 31;
    }
    if (a1 >= 9) {
        a1 = 0;
    }
    b = a1 * 256 + (int)&g_43d958;
    p = g_45a770;
    if ((unsigned)*(int *)p > d) {
        a = *(int *)(p + d * 4 + 4);
        c = (unsigned)a / 2 * 2 + g_45a770;
        sub_41342a(320, 240, c, 0, 0, g_45aa90, 0, 0, 0, 0, 0, 0, 0, -1, 0, b);
    }
}
