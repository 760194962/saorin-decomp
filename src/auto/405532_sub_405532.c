#include <windows.h>
#include <mmsystem.h>

// SYMBOL 0x45627C g_cd_dev

extern int g_cd_dev;

// FUNCTION 0x405532
int sub_405532(void)
{
    int p[3];
    int a;
    int b;
    int c;
    int d[2];
    int e;

    if (g_cd_dev) {
        return -1;
    }
    c = 0;
    p[0] = "cdaudio";
    c = mciSendCommandA(0, 2051, 8192, (int)&b);
    if (!c) {
        g_cd_dev = a;
    }
    if (!c) {
        d[0] = 10;
        c = mciSendCommandA(g_cd_dev, 2061, 1024, (int)&e) | c;
        if (c) {
            mciSendCommandA(g_cd_dev, 2052, 0, 0);
        }
    }
    if (c) {
        g_cd_dev = 0;
    }
    return c;
}
