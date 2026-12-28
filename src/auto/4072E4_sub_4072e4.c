#include <windows.h>

// SYMBOL 0x423CC2 sub_423cc2
// SYMBOL 0x43D958 g_43d958
// SYMBOL 0x45C930 g_45c930
// SYMBOL 0x45C934 g_45c934
// SYMBOL 0x45C938 g_45c938
// SYMBOL 0x45C93C g_45c93c
// SYMBOL 0x45C944 g_45c944
// SYMBOL 0x45C948 g_45c948
// SYMBOL 0x45C94C g_45c94c
// SYMBOL 0x45C950 g_45c950

int sub_423cc2();
extern int g_43d958;
extern int g_45c930[];
extern int g_45c934[];
extern int g_45c938[];
extern int g_45c93c[];
extern int g_45c944[];
extern int g_45c948[];
extern int g_45c94c[];
extern int g_45c950[];

// FUNCTION 0x4072E4
int sub_4072e4(void)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;

    for (c = 0; c < 30; c++) {
        if (g_45c934[c * 9] == 1 && g_45c944[c * 9]) {
            d = g_45c94c[c * 9];
            if (d == -1 || d >= 9) {
                e = 0;
            } else {
                e = d * 256 + (int)&g_43d958;
            }
            p = g_45c944[c * 9];
            a = *(unsigned short *)p;
            p += 2;
            b = *(unsigned short *)p;
            p += 2;
            sub_423cc2(p, a, b, 0, 0, g_45c938[c * 9], g_45c93c[c * 9], g_45c930[c * 9], e, g_45c950[c * 9], g_45c948[c * 9]);
        }
    }
}
