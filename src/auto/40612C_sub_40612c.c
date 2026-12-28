#include <windows.h>
#include <mmsystem.h>

// SYMBOL 0x43C4EC g_43c4ec
// SYMBOL 0x455DB8 g_455db8
// SYMBOL 0x456280 g_music_on
// SYMBOL 0x45628C g_45628c

extern int g_43c4ec;
extern int g_455db8;
extern int g_music_on;
extern int g_45628c;

// FUNCTION 0x40612C
int sub_40612c(void)
{
    if (g_45628c) {
        if (g_43c4ec == 1) {
            waveOutPause(g_455db8);
            g_43c4ec = 2;
            return;
        }
        if (g_43c4ec == 2 && g_music_on == 1) {
            waveOutRestart(g_455db8);
            g_43c4ec = 1;
        }
    }
}
