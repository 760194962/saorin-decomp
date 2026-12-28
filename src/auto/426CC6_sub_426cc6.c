#include <windows.h>

// SYMBOL 0x4126F6 sub_4126f6
// SYMBOL 0x423BD0 sub_423bd0
// SYMBOL 0x423C3E sub_423c3e
// SYMBOL 0x424850 sub_424850
// SYMBOL 0x424C2C sub_424c2c
// SYMBOL 0x45A730 g_45a730
// SYMBOL 0x45A758 g_45a758
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45CEF0 g_45cef0
// SYMBOL 0x45CEF4 g_45cef4
// SYMBOL 0x45CEF8 g_45cef8
// SYMBOL 0x45CF08 g_45cf08

int sub_4126f6();
int sub_423bd0();
int sub_423c3e();
int sub_424850();
int sub_424c2c();
extern int g_45a730;
extern int g_45a758;
extern int g_45ab74;
extern int g_45cef0;
extern int g_45cef4;
extern int g_45cef8;
extern int g_45cf08;

// FUNCTION 0x426CC6
int sub_426cc6(void)
{
    if (g_45ab74 == 9) {
        return;
    }
    sub_423bd0();
    if (g_45a758) {
        if (g_45a730) {
            sub_4126f6(0, 0, 0, 0, g_45a758, g_45a730, 0);
        }
    }
    if (g_45cef0 == 1 && g_45cf08) {
        sub_424850(g_45cef4, g_45cef8, 0, 0, g_45cf08);
    }
    sub_423c3e();
    sub_424c2c();
}
