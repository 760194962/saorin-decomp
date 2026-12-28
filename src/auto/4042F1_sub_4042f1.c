#include <windows.h>

// SYMBOL 0x404132 sub_404132
// SYMBOL 0x4043CB sub_4043cb
// SYMBOL 0x404490 sub_404490
// SYMBOL 0x407046 sub_407046
// SYMBOL 0x41F7D0 str_printf
// SYMBOL 0x423BD0 sub_423bd0
// SYMBOL 0x423C3E sub_423c3e
// SYMBOL 0x424850 sub_424850
// SYMBOL 0x424C2C sub_424c2c
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45C930 g_45c930
// SYMBOL 0x45C934 g_45c934
// SYMBOL 0x45C938 g_45c938
// SYMBOL 0x45C93C g_45c93c
// SYMBOL 0x45CEF0 g_45cef0
// SYMBOL 0x45CEF4 g_45cef4
// SYMBOL 0x45CEF8 g_45cef8
// SYMBOL 0x45CF08 g_45cf08

int sub_404132();
int sub_4043cb();
int sub_404490();
int sub_407046();
int str_printf();
int sub_423bd0();
int sub_423c3e();
int sub_424850();
int sub_424c2c();
extern int g_45ab74;
extern int g_45c930;
extern int g_45c934;
extern int g_45c938;
extern int g_45c93c;
extern int g_45cef0;
extern int g_45cef4;
extern int g_45cef8;
extern int g_45cf08;

// FUNCTION 0x4042F1
int sub_4042f1(int a1)
{
    int p[13];

    if (g_45ab74 == 9) {
        return;
    }
    sub_4043cb(1);
    sub_423bd0();
    if (g_45cef0 == 1) {
        if (g_45cf08) {
            sub_424850(g_45cef4, g_45cef8, 0, 0, g_45cf08);
        }
    }
    sub_423c3e();
    sub_424c2c();
    str_printf((int)p, "song%03d.grp", a1);
    sub_407046("saorin05.pak", (int)p, 0);
    g_45c934 = 1;
    g_45c930 = 1;
    g_45c938 = 0;
    g_45c93c = 40;
    sub_4043cb(0);
    sub_404132();
    sub_404490(1);
}
