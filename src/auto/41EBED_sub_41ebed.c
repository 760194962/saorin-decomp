#include <windows.h>

// SYMBOL 0x43EF18 g_43ef18
// SYMBOL 0x45ACB0 g_45acb0

extern int g_43ef18[];
extern int g_45acb0[];

// FUNCTION 0x41EBED
int sub_41ebed(int a1)
{
    int p;

    p = (int)g_45acb0 + a1 * 56;
    *(int *)(p + 8) = g_43ef18[*(int *)(p + 16)];
    (*(int *)(p + 16))++;
    if ((unsigned)*(int *)(p + 16) >= 12) {
        *(int *)(p + 16) = 0;
        *(int *)(p + 20) = 3;
    }
}
