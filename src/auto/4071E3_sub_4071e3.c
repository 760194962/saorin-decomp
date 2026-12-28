#include <windows.h>

// SYMBOL 0x45C930 g_45c930
// SYMBOL 0x45C934 g_45c934
// SYMBOL 0x45C938 g_45c938
// SYMBOL 0x45C93C g_45c93c
// SYMBOL 0x45C940 g_45c940
// SYMBOL 0x45C944 g_45c944
// SYMBOL 0x45C948 g_45c948
// SYMBOL 0x45C94C g_45c94c
// SYMBOL 0x45C950 g_45c950

extern int g_45c930[];
extern int g_45c934[];
extern int g_45c938[];
extern int g_45c93c[];
extern int g_45c940[];
extern int g_45c944[];
extern int g_45c948[];
extern int g_45c94c[];
extern int g_45c950[];

// FUNCTION 0x4071E3
int sub_4071e3(void)
{
    int p;

    for (p = 0; p < 30; p++) {
        if (g_45c940[p * 9]) {
            GlobalUnlock(g_45c940[p * 9]);
            GlobalFree(g_45c940[p * 9]);
            g_45c930[p * 9] = 0;
            g_45c934[p * 9] = 0;
            g_45c938[p * 9] = 0;
            g_45c93c[p * 9] = 0;
            g_45c940[p * 9] = 0;
            g_45c944[p * 9] = 0;
            g_45c948[p * 9] = -1;
            g_45c94c[p * 9] = -1;
            g_45c950[p * 9] = -1;
        }
    }
}
