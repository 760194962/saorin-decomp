#include <windows.h>

// SYMBOL 0x42863D sub_42863d
// SYMBOL 0x45AC80 g_45ac80
// SYMBOL 0x45CEF0 g_45cef0
// SYMBOL 0x45CEF4 g_45cef4
// SYMBOL 0x45CEF8 g_45cef8

int sub_42863d();
extern int g_45ac80;
extern int g_45cef0;
extern int g_45cef4;
extern int g_45cef8;

// FUNCTION 0x4206B0
int sub_4206b0(void)
{
    if (!g_45ac80) {
        sub_42863d(300, 420, 0);
        g_45cef4 = 28;
        g_45cef8 = 29;
        g_45cef0 = 0;
        g_45ac80 = 1;
        return;
    }
    sub_42863d(300, 160, 0);
    g_45cef4 = 28;
    g_45cef8 = 289;
    g_45cef0 = 0;
    g_45ac80 = 0;
}
