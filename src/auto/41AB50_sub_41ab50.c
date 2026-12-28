#include <windows.h>

// SYMBOL 0x43E39C g_43e39c
// SYMBOL 0x45A6D0 g_45a6d0
// SYMBOL 0x45AB80 g_45ab80

extern char *g_43e39c;
extern int g_45a6d0;
extern int g_45ab80;

// FUNCTION 0x41AB50
int __stdcall sub_41ab50(int a1, int a2)
{
    short p;
    short a;
    int b;
    char c[84];

    GetWindowTextA(a1, (int)c, 80);
    b = GetWindowTextLengthA(a1);
    c[b] = 0;
    a = 1;
    for (p = 0; lstrlenA(g_43e39c) > p; p++) {
        if (g_43e39c[p] != c[p]) {
            a = 0;
            break;
        }
    }
    if (a == 1) {
        g_45a6d0 = a1;
        g_45ab80 = 1;
    }
    return !g_45ab80 ? 1 : 0;
}
