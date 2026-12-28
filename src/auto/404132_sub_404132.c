#include <windows.h>

// SYMBOL 0x4072E4 sub_4072e4
// SYMBOL 0x423BD0 sub_423bd0
// SYMBOL 0x423C3E sub_423c3e
// SYMBOL 0x424850 sub_424850
// SYMBOL 0x424C2C sub_424c2c
// SYMBOL 0x426448 sub_426448
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45CEF0 g_45cef0
// SYMBOL 0x45CEF4 g_45cef4
// SYMBOL 0x45CEF8 g_45cef8
// SYMBOL 0x45CF08 g_45cf08

int sub_4072e4();
int sub_423bd0();
int sub_423c3e();
int sub_424850();
int sub_424c2c();
int sub_426448();
extern int g_45ab74;
extern int g_45cef0;
extern int g_45cef4;
extern int g_45cef8;
extern int g_45cf08;

// FUNCTION 0x404132
int sub_404132(void)
{
    int p;
    int a;
    unsigned char b;

    sub_426448((int)&a, (int)&p, (int)&b);
    if (b & 16) {
        g_45ab74 = 9;
    }
    if (g_45ab74 == 9) {
        return;
    }
    sub_423bd0();
    sub_4072e4();
    if (g_45cef0 == 1) {
        if (g_45cf08) {
            sub_424850(g_45cef4, g_45cef8, 0, 0, g_45cf08);
        }
    }
    sub_423c3e();
    sub_424c2c();
}
