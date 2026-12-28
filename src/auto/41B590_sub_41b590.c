#include <windows.h>

// SYMBOL 0x412282 sub_412282
// SYMBOL 0x45A214 g_45a214
// SYMBOL 0x45A218 g_45a218
// SYMBOL 0x45A24C g_45a24c
// SYMBOL 0x45A264 g_45a264
// SYMBOL 0x45A730 g_45a730
// SYMBOL 0x45A758 g_45a758
// SYMBOL 0x45AACC g_45aacc
// SYMBOL 0x45AAF4 g_45aaf4
// SYMBOL 0x45AB10 g_45ab10
// SYMBOL 0x45AB70 g_45ab70
// SYMBOL 0x45B270 g_45b270
// SYMBOL 0x45B280 g_45b280
// SYMBOL 0x45B288 g_45b288

int sub_412282();
extern int g_45a214;
extern int g_45a218;
extern int g_45a24c;
extern int g_45a264;
extern int g_45a730;
extern int g_45a758;
extern int g_45aacc;
extern int g_45aaf4;
extern int g_45ab10;
extern int g_45ab70;
extern int g_45b270;
extern int g_45b280;
extern int g_45b288;

// FUNCTION 0x41B590
int sub_41b590(void)
{
    int p;

    g_45a214 = 0;
    g_45a218 = 0;
    g_45b280 = 0;
    g_45b288 = 0;
    g_45aacc = 0;
    g_45a264 = 0;
    g_45a24c = 0;
    g_45aaf4 = 0;
    g_45b270 = 0;
    g_45a758 = 0;
    g_45ab70 = 0;
    g_45a730 = 0;
    for (p = 0; p < 5; p++) {
        sub_412282(p * 16 + (int)&g_45ab10);
    }
}
