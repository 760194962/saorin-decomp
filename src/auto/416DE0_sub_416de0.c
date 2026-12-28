#include <windows.h>

// SYMBOL 0x41342A sub_41342a
// SYMBOL 0x43D2B0 g_43d2b0
// SYMBOL 0x43D310 g_43d310
// SYMBOL 0x45A770 g_45a770
// SYMBOL 0x45A8A0 g_45a8a0
// SYMBOL 0x45A8A4 g_45a8a4
// SYMBOL 0x45A8A8 g_45a8a8
// SYMBOL 0x45AA90 g_45aa90

int sub_41342a();
extern int g_43d2b0[];
extern int g_43d310[];
extern int g_45a770;
extern int g_45a8a0[];
extern int g_45a8a4[];
extern int g_45a8a8[];
extern int g_45aa90;

// FUNCTION 0x416DE0
int sub_416de0(void)
{
    int a;
    int b;
    int c;
    int d;
    int p;

    for (b = 0; b < 24; b++) {
        if (!g_45a8a8[b * 5]) {
            p = g_45a770;
            if (!g_45a8a4[b * 5]) {
                d = 24;
            } else {
                d = g_45a8a0[b * 5];
            }
            if ((unsigned)*(int *)p > 25) {
                a = *(int *)(p + 104);
                c = (unsigned)a / 2 * 2 + g_45a770;
                sub_41342a(g_43d2b0[b] + 2, g_43d310[b] + 2, c, 0, 0, g_45aa90, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
            }
            if ((unsigned)*(int *)p > d) {
                a = *(int *)(p + d * 4 + 4);
                c = (unsigned)a / 2 * 2 + g_45a770;
                sub_41342a(g_43d2b0[b], g_43d310[b], c, 0, 0, g_45aa90, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
            }
        }
    }
}
