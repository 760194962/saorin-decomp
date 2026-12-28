#include <windows.h>

// SYMBOL 0x43EEB8 g_43eeb8
// SYMBOL 0x45A21C g_45a21c
// SYMBOL 0x45AAE0 g_45aae0
// SYMBOL 0x45ACB0 g_45acb0

extern int g_43eeb8[];
extern int g_45a21c;
extern int g_45aae0[];
extern int g_45acb0[];

// FUNCTION 0x41EDF6
int sub_41edf6(int a1)
{
    int p;

    p = (int)g_45acb0 + a1 * 56;
    *(int *)(p + 8) = g_43eeb8[*(int *)(p + 16)];
    *(int *)p += 8;
    (*(int *)(p + 16))++;
    if ((unsigned)*(int *)(p + 36) > 1) {
        *(int *)(p + 36) -= 2;
    } else {
        *(int *)(p + 36) = 0;
    }
    if ((unsigned)*(int *)(p + 16) >= 4) {
        *(int *)(p + 16) = 0;
        if (!*(int *)(p + 36)) {
            *(int *)(p + 24) = 0;
            *(int *)(p + 20) = 4;
        }
    }
    if ((unsigned)*(int *)p >= 592) {
        g_45aae0[g_45a21c] = a1;
        g_45a21c++;
        *(int *)(p + 20) = 1;
        *(int *)(p + 8) = 12;
    }
}
