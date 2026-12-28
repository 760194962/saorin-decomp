#include <windows.h>
#include <mmsystem.h>

// SYMBOL 0x43C4E8 g_cd_playing
// SYMBOL 0x455DC0 g_455dc0
// SYMBOL 0x456278 g_cd_loop
// SYMBOL 0x45627C g_cd_dev

extern int g_cd_playing;
extern int g_455dc0;
extern int g_cd_loop;
extern int g_cd_dev;

// FUNCTION 0x405A14
int sub_405a14(int a1)
{
    int p;
    int a[2];
    int b;
    int c;
    int d;
    int e;
    int f;

    f = a1;
    if (g_cd_playing == 1) {
        a[0] = 2;
        p = mciSendCommandA(g_cd_dev, 2068, 256, (int)&c);
        if (p) {
            return p;
        }
        g_455dc0 = b;
        g_cd_playing = 2;
        f = a1;
        p = mciSendCommandA(g_cd_dev, 2056, 1, (int)&f);
        if (p) {
            return p;
        }
    } else if (g_cd_playing == 2) {
        if (g_cd_loop == 1) {
            e = g_455dc0;
            d = (g_455dc0 & 255) + 1;
            p = mciSendCommandA(g_cd_dev, 2054, 13, (int)&f);
            if (p) {
                return p;
            }
        }
        g_cd_playing = 1;
    }
    return 0;
}
