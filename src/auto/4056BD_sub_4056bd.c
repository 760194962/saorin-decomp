#include <windows.h>

// SYMBOL 0x40573D cd_close
// SYMBOL 0x40579B sub_40579b
// SYMBOL 0x4059B6 cd_stop
// SYMBOL 0x405FD6 sub_405fd6
// SYMBOL 0x456278 g_cd_loop
// SYMBOL 0x456280 g_music_on
// SYMBOL 0x459EBC g_459ebc

int cd_close();
int sub_40579b();
int cd_stop();
int sub_405fd6();
extern int g_cd_loop;
extern int g_music_on;
extern int g_459ebc;

// FUNCTION 0x4056BD
int sub_4056bd(int a1)
{
    int p;
    int a;

    cd_stop(g_459ebc);
    p = cd_close(a1);
    p |= sub_40579b(a1);
    for (a = 0; a < 30; a++) {
        sub_405fd6(a);
    }
    g_cd_loop = 0;
    g_music_on = 0;
    return p;
}
