#include <windows.h>
#include <mmsystem.h>

// SYMBOL 0x405532 sub_405532
// SYMBOL 0x40573D cd_close
// SYMBOL 0x40586A sub_40586a
// SYMBOL 0x43C4E8 g_cd_playing
// SYMBOL 0x455DBC g_455dbc
// SYMBOL 0x456278 g_cd_loop
// SYMBOL 0x45627C g_cd_dev

int sub_405532();
int cd_close();
int sub_40586a();
extern int g_cd_playing;
extern int g_455dbc;
extern int g_cd_loop;
extern int g_cd_dev;

// FUNCTION 0x405902
int sub_405902(int a1)
{
    int p;
    int a[2];
    int b;
    int c;

    if (!g_cd_loop) {
        return 0;
    }
    if (g_cd_playing == 1) {
        c = a1;
        a[0] = 4;
        p = mciSendCommandA(g_cd_dev, 2068, 257, (int)&c);
        if (p) {
            cd_close(a1);
            sub_405532(a1);
            return p;
        }
        if (b == 525) {
            p = sub_40586a(a1, g_455dbc);
            return p;
        }
    }
    return 0;
}
