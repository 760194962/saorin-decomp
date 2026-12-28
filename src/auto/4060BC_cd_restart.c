#include <windows.h>
#include <mmsystem.h>

// SYMBOL 0x43C4EC g_43c4ec
// SYMBOL 0x455DB8 g_455db8
// SYMBOL 0x456288 g_456288
// SYMBOL 0x45628C g_45628c
// SYMBOL 0x45A728 g_45a728

extern int g_43c4ec;
extern int g_455db8;
extern int g_456288;
extern int g_45628c;
extern int g_45a728;

// FUNCTION 0x4060BC
int cd_restart(void)
{
    if (g_45628c && g_43c4ec) {
        g_43c4ec = 0;
        g_45a728 = 0;
        waveOutReset(g_455db8);
        waveOutUnprepareHeader(g_455db8, (int)&g_456288 + 8, 32);
        g_456288 = 0;
        g_45628c = 0;
    }
}
