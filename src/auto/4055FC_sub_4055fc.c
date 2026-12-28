#include <windows.h>
#include <mmsystem.h>

// SYMBOL 0x455DB8 g_455db8
// SYMBOL 0x459EBC g_459ebc
// SYMBOL 0x45AC7C g_45ac7c

extern int g_455db8;
extern int g_459ebc;
extern int g_45ac7c;

// FUNCTION 0x4055FC
int sub_4055fc(void)
{
    int p;
    short a;
    short b;
    int c;
    int d;
    short e;

    WaitForSingleObject(g_45ac7c, -1);
    p = 0;
    if (!g_455db8) {
        e = 1;
        *(short *)((char *)&e + 2) = 1;
        d = 11025;
        c = 22050;
        b = 2;
        *(short *)((char *)&b + 2) = 16;
        a = 0;
        p = waveOutOpen((int)&g_455db8, 0, (int)&e, g_459ebc, 0, 65536);
        if (p) {
            waveOutReset(g_455db8);
            waveOutClose(g_455db8);
            g_455db8 = 0;
        }
    }
    ReleaseSemaphore(g_45ac7c, 1, 0);
    return p;
}
