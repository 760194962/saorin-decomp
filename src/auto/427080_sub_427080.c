#include <windows.h>

// SYMBOL 0x41342A sub_41342a
// SYMBOL 0x45A240 g_45a240
// SYMBOL 0x45A6E0 g_45a6e0
// SYMBOL 0x45ACB0 g_45acb0

int sub_41342a();
extern int g_45a240;
extern int g_45a6e0;
extern int g_45acb0[];

// FUNCTION 0x427080
int sub_427080(void)
{
    int p;
    int a;
    int b;
    int c;
    int d;

    for (c = 0; c < 5; c++) {
        a = g_45a6e0;
        d = g_45a6e0;
        p = (int)g_45acb0 + c * 56;
        if ((unsigned)*(int *)(p + 8) < *(int *)a) {
            b = *(int *)(c * 52 + *(int *)(p + 8) * 4 + a + 4);
            d += b & -2;
            sub_41342a(*(int *)p, *(int *)(p + 4), d, 0, 0, g_45a240, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
        }
    }
}
