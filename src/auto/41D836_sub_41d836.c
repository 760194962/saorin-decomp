#include <windows.h>

// SYMBOL 0x407046 sub_407046
// SYMBOL 0x45C930 g_45c930
// SYMBOL 0x45C934 g_45c934
// SYMBOL 0x45C938 g_45c938
// SYMBOL 0x45C93C g_45c93c
// SYMBOL 0x45C944 g_45c944

int sub_407046();
extern int g_45c930[];
extern int g_45c934[];
extern int g_45c938[];
extern int g_45c93c[];
extern int g_45c944[];

// FUNCTION 0x41D836
int sub_41d836(int a1, int a2, int a3)
{
    int p;
    int a;
    int b;

    sub_407046(a1, a2, a3);
    g_45c934[a3 * 9] = 1;
    g_45c930[a3 * 9] = 1;
    g_45c938[a3 * 9] = 24;
    g_45c93c[a3 * 9] = 24;
    if (g_45c944[a3 * 9]) {
        b = g_45c944[a3 * 9];
        p = *(unsigned short *)b;
        a = *(unsigned short *)(b + 2);
        g_45c938[a3 * 9] = (314 - p >> 1) + 24;
        g_45c93c[a3 * 9] = (218 - a >> 1) + 24;
    }
}
