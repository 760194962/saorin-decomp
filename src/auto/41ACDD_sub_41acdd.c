#include <windows.h>

// SYMBOL 0x41AEF7 sub_41aef7
// SYMBOL 0x43E39C g_43e39c
// SYMBOL 0x459EBC g_459ebc
// SYMBOL 0x45AAD8 g_45aad8

int __stdcall sub_41aef7();
extern int g_43e39c;
extern int g_459ebc;
extern int g_45aad8;

// FUNCTION 0x41ACDD
int sub_41acdd(void)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int g;
    int h;
    int i;
    int j;
    int k;

    j = 32;
    i = sub_41aef7;
    h = 0;
    g = 4;
    f = g_45aad8;
    e = LoadIconA(g_45aad8, "IDI_SAORIN");
    p = LoadIconA(g_45aad8, "IDI_SAORIN");
    d = LoadCursorA(0, 32512);
    c = GetStockObject(4);
    b = 101;
    a = "LEAF";
    k = 48;
    if (!(unsigned short)RegisterClassExA((int)&k)) {
        return 0;
    }
    g_459ebc = CreateWindowExA(0, "LEAF", g_43e39c, 0x2cf0000, 0, 0, GetSystemMetrics(0), GetSystemMetrics(1), 0, 0, g_45aad8, 0);
    if (!g_459ebc) {
        return 0;
    }
    UpdateWindow(g_459ebc);
    return 1;
}
