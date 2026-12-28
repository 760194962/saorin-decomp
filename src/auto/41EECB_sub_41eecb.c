#include <windows.h>

// SYMBOL 0x45ACB0 g_45acb0

extern int g_45acb0[];

// FUNCTION 0x41EECB
int sub_41eecb(int a1)
{
    int p;

    p = (int)g_45acb0 + a1 * 56;
    *(int *)(p + 8) = 0;
    if (*(int *)(p + 24) == 250) {
        *(int *)(p + 20) = 0;
    }
    (*(int *)(p + 24))++;
}
