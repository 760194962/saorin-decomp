#include <windows.h>
#include <mmsystem.h>

// SYMBOL 0x455DB8 g_455db8
// SYMBOL 0x45AC7C g_45ac7c

extern int g_455db8;
extern int g_45ac7c;

// FUNCTION 0x40579B
int sub_40579b(void)
{
    int p;

    WaitForSingleObject(g_45ac7c, -1);
    p = 0;
    if (g_455db8) {
        p = waveOutReset(g_455db8);
        p = waveOutClose(g_455db8) | p;
        g_455db8 = 0;
    }
    ReleaseSemaphore(g_45ac7c, 1, 0);
    return p;
}
