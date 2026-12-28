#include <windows.h>

// SYMBOL 0x42863D sub_42863d
// SYMBOL 0x450558 g_450558
// SYMBOL 0x450560 g_450560
// SYMBOL 0x450568 g_450568
// SYMBOL 0x450570 g_450570
// SYMBOL 0x450578 g_450578
// SYMBOL 0x45CEF0 g_45cef0
// SYMBOL 0x45CEF4 g_45cef4
// SYMBOL 0x45CEF8 g_45cef8
// SYMBOL 0x45CF0C g_45cf0c

int sub_42863d();
extern int g_450558[];
extern int g_450560[];
extern int g_450568[];
extern int g_450570[];
extern int g_450578[];
extern int g_45cef0[];
extern int g_45cef4[];
extern int g_45cef8[];
extern int g_45cf0c;

// FUNCTION 0x4223A0
int sub_4223a0(void)
{
    int p;
    int a;

    for (p = 0; p < 2; p++) {
        a = g_450558[p];
        sub_42863d(g_450560[p], g_450568[p], a);
        g_45cef4[a * 7] = g_450570[p];
        g_45cef8[a * 7] = g_450578[p];
        g_45cef0[a * 7] = 1;
    }
    g_45cf0c = 0;
}
