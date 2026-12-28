#include <windows.h>

// SYMBOL 0x405FD6 sub_405fd6
// SYMBOL 0x4123DA sub_4123da
// SYMBOL 0x45A214 g_45a214
// SYMBOL 0x45A218 g_45a218
// SYMBOL 0x45A24C g_45a24c
// SYMBOL 0x45A264 g_45a264
// SYMBOL 0x45AACC g_45aacc
// SYMBOL 0x45AAF4 g_45aaf4
// SYMBOL 0x45AB10 g_45ab10
// SYMBOL 0x45AC50 g_45ac50
// SYMBOL 0x45B280 g_45b280
// SYMBOL 0x45B288 g_45b288

int sub_405fd6();
int sub_4123da();
extern int g_45a214;
extern int g_45a218;
extern int g_45a24c;
extern int g_45a264;
extern int g_45aacc;
extern int g_45aaf4;
extern int g_45ab10;
extern int g_45ac50[];
extern int g_45b280;
extern int g_45b288;

// FUNCTION 0x41B823
int sub_41b823(void)
{
    int p;

    if (g_45a214) {
        GlobalUnlock(g_45a214);
        GlobalFree(g_45a214);
        g_45a214 = 0;
        g_45a218 = 0;
    }
    if (g_45b280) {
        GlobalUnlock(g_45b280);
        GlobalFree(g_45b280);
        g_45b280 = 0;
        g_45b288 = 0;
    }
    if (g_45aacc) {
        GlobalUnlock(g_45aacc);
        GlobalFree(g_45aacc);
        g_45aacc = 0;
        g_45a264 = 0;
    }
    if (g_45a24c) {
        GlobalUnlock(g_45a24c);
        GlobalFree(g_45a24c);
        g_45a24c = 0;
        g_45aaf4 = 0;
    }
    for (p = 0; p < 5; p++) {
        sub_4123da(p * 16 + (int)&g_45ab10);
    }
    for (p = 0; p < 10; p++) {
        sub_405fd6(g_45ac50[p]);
    }
}
