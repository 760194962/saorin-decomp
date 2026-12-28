#include <windows.h>
#include <mmsystem.h>

// SYMBOL 0x405532 sub_405532
// SYMBOL 0x40573D cd_close
// SYMBOL 0x43C4E8 g_cd_playing
// SYMBOL 0x455DBC g_455dbc
// SYMBOL 0x456278 g_cd_loop
// SYMBOL 0x45627C g_cd_dev

int sub_405532();
int cd_close();
extern int g_cd_playing;
extern int g_455dbc;
extern int g_cd_loop;
extern int g_cd_dev;

// FUNCTION 0x40586A
int sub_40586a(int a1, int a2)
{
    int p;
    int a;
    int b;
    int c;

    g_455dbc = a2;
    g_cd_playing = 1;
    if (!g_cd_loop) {
        return 0;
    }
    b = *(unsigned char *)&a2;
    a = (unsigned char)(a2 + 1);
    c = a1;
    p = mciSendCommandA(g_cd_dev, 2054, 13, (int)&c);
    if (p) {
        cd_close(a1);
        sub_405532(a1);
        return p;
    }
    return 0;
}
