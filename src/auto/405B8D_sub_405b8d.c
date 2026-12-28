#include <windows.h>
#include <mmsystem.h>

// SYMBOL 0x4055FC sub_4055fc
// SYMBOL 0x40579B sub_40579b
// SYMBOL 0x417DDF sub_417ddf
// SYMBOL 0x43C4EC g_43c4ec
// SYMBOL 0x43C4F0 g_43c4f0
// SYMBOL 0x455DB8 g_455db8
// SYMBOL 0x455DC8 g_455dc8
// SYMBOL 0x456280 g_music_on
// SYMBOL 0x456288 g_456288
// SYMBOL 0x45628C g_45628c
// SYMBOL 0x459EBC g_459ebc
// SYMBOL 0x45A728 g_45a728

int sub_4055fc();
int sub_40579b();
int sub_417ddf();
extern int g_43c4ec;
extern int g_43c4f0;
extern int g_455db8;
extern int g_455dc8[];
extern int g_music_on;
extern int g_456288;
extern int g_45628c;
extern int g_459ebc;
extern int g_45a728;

// FUNCTION 0x405B8D
int sub_405b8d(int a1, int a2)
{
    if (a1 < 0 || a1 >= 30) {
        return 1;
    }
    if (!g_music_on) {
        return 0;
    }
    if (a2 >= g_43c4f0 || !g_45a728) {
        if (g_456288) {
            g_43c4ec = 0;
            g_45a728 = 0;
            waveOutReset(g_455db8);
            waveOutUnprepareHeader(g_455db8, (int)&g_456288 + 8, 32);
            g_456288 = 0;
            g_45628c = 0;
        }
        sub_417ddf((int)&g_456288, (int)g_455dc8 + a1 * 40, 40);
        if (waveOutPrepareHeader(g_455db8, (int)&g_456288 + 8, 32)) {
            sub_40579b(g_459ebc);
            sub_4055fc(g_459ebc);
            waveOutPrepareHeader(g_455db8, (int)&g_456288 + 8, 32);
        }
        waveOutWrite(g_455db8, (int)&g_456288 + 8, 32);
        g_43c4ec = 1;
        g_45a728 = 1;
        g_43c4f0 = a2;
        return;
    }
    return 1;
}
