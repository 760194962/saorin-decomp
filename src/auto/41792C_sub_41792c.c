#include <windows.h>

// SYMBOL 0x459EBC g_459ebc

extern int g_459ebc;

// FUNCTION 0x41792C
int sub_41792c(int a1, int a2)
{
    int p;
    int a;

    a = a1;
    p = a2;
    ClientToScreen(g_459ebc, (int)&a);
    if (SetCursorPos(a, p) == 1) {
        return 0;
    }
    return 1;
}
