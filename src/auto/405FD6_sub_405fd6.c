#include <windows.h>
#include <mmsystem.h>

// SYMBOL 0x43C4EC g_43c4ec
// SYMBOL 0x455DB8 g_455db8
// SYMBOL 0x455DC8 g_455dc8
// SYMBOL 0x455DCC g_455dcc
// SYMBOL 0x456288 g_456288
// SYMBOL 0x45628C g_45628c
// SYMBOL 0x45A728 g_45a728

extern int g_43c4ec;
extern int g_455db8;
extern int g_455dcc[];
extern int g_456288;
extern int g_455dc8[];
extern int g_45628c;
extern int g_45a728;

// FUNCTION 0x405FD6
int sub_405fd6(int a1)
{
    if (a1 < 0 || a1 >= 30) {
        return;
    }
    if (g_455dc8[a1 * 10]) {
        if (g_455dc8[a1 * 10] == g_456288) {
            g_43c4ec = 0;
            g_45a728 = 0;
            waveOutReset(g_455db8);
            waveOutUnprepareHeader(g_455db8, (int)&g_456288 + 8, 32);
            g_456288 = 0;
            g_45628c = 0;
        }
        GlobalUnlock(g_455dc8[a1 * 10]);
        GlobalFree(g_455dc8[a1 * 10]);
        g_455dc8[a1 * 10] = 0;
        g_455dcc[a1 * 10] = 0;
    }
}
