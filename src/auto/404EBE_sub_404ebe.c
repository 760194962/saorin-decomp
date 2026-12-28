#include <windows.h>

// SYMBOL 0x405FD6 sub_405fd6
// SYMBOL 0x45A210 g_45a210
// SYMBOL 0x45A240 g_45a240
// SYMBOL 0x45A2C0 g_45a2c0
// SYMBOL 0x45A6E0 g_45a6e0
// SYMBOL 0x45A6EC g_45a6ec
// SYMBOL 0x45AAA0 g_45aaa0
// SYMBOL 0x45AAD0 g_45aad0
// SYMBOL 0x45AC78 g_45ac78
// SYMBOL 0x45AC9C g_45ac9c

int sub_405fd6();
extern int g_45a210;
extern int g_45a240;
extern int g_45a2c0;
extern int g_45a6e0;
extern int g_45a6ec;
extern int g_45aaa0[];
extern int g_45aad0;
extern int g_45ac78;
extern int g_45ac9c;

// FUNCTION 0x404EBE
int sub_404ebe(void)
{
    int p;

    if (g_45ac78) {
        GlobalUnlock(g_45ac78);
        GlobalFree(g_45ac78);
        g_45ac78 = 0;
        g_45ac9c = 0;
    }
    if (g_45aad0) {
        GlobalUnlock(g_45aad0);
        GlobalFree(g_45aad0);
        g_45aad0 = 0;
        g_45a2c0 = 0;
    }
    if (g_45a6ec) {
        GlobalUnlock(g_45a6ec);
        GlobalFree(g_45a6ec);
        g_45a6ec = 0;
        g_45a6e0 = 0;
    }
    if (g_45a210) {
        GlobalUnlock(g_45a210);
        GlobalFree(g_45a210);
        g_45a210 = 0;
        g_45a240 = 0;
    }
    for (p = 0; p < 10; p++) {
        sub_405fd6(g_45aaa0[p]);
    }
}
