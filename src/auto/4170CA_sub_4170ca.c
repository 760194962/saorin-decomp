#include <windows.h>

// SYMBOL 0x41342A sub_41342a
// SYMBOL 0x43D958 g_43d958
// SYMBOL 0x45A770 g_45a770
// SYMBOL 0x45A880 g_45a880
// SYMBOL 0x45AA90 g_45aa90
// SYMBOL 0x45AAC8 g_45aac8

int sub_41342a();
extern int g_43d958;
extern int g_45a770;
extern int g_45a880;
extern int g_45aa90;
extern int g_45aac8;

// FUNCTION 0x4170CA
int sub_4170ca(int a1)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;

    if (!g_45aac8) {
        return;
    }
    p = (g_45a880 + 1) / 10;
    a = (g_45a880 + 1) % 10;
    if (!p) {
        p = a;
        a = 100;
    }
    if (a1 >= 9) {
        a1 = 0;
    }
    d = a1 * 256 + (int)&g_43d958;
    b = g_45a770;
    if ((unsigned)*(int *)b > 32) {
        c = *(int *)(b + 132);
        e = (unsigned)c / 2 * 2 + g_45a770;
        sub_41342a(320, 240, e, 0, 0, g_45aa90, 0, 0, 0, 0, 0, 0, 0, -1, 0, d);
    }
    if ((unsigned)(p + 33) < *(int *)b) {
        c = *(int *)(b + p * 4 + 136);
        e = (unsigned)c / 2 * 2 + g_45a770;
        sub_41342a(320, 240, e, 0, 0, g_45aa90, 0, 0, 0, 0, 0, 0, 0, -1, 0, d);
    }
    if (a != 100 && (unsigned)(a + 33) < *(int *)b) {
        c = *(int *)(b + a * 4 + 136);
        e = (unsigned)c / 2 * 2 + g_45a770;
        sub_41342a(352, 240, e, 0, 0, g_45aa90, 0, 0, 0, 0, 0, 0, 0, -1, 0, d);
    }
}
