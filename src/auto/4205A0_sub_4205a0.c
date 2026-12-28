#include <windows.h>

// SYMBOL 0x42863D sub_42863d
// SYMBOL 0x428721 sub_428721
// SYMBOL 0x43F298 g_43f298
// SYMBOL 0x43F308 g_43f308
// SYMBOL 0x43F378 g_43f378
// SYMBOL 0x43F3E8 g_43f3e8
// SYMBOL 0x43F458 g_43f458
// SYMBOL 0x45AC80 g_45ac80
// SYMBOL 0x45CEF0 g_45cef0
// SYMBOL 0x45CEF4 g_45cef4
// SYMBOL 0x45CEF8 g_45cef8

int sub_42863d();
int sub_428721();
extern int g_43f298[];
extern int g_43f308[];
extern int g_43f378[];
extern int g_43f3e8[];
extern int g_43f458[];
extern int g_45ac80;
extern int g_45cef0[];
extern int g_45cef4[];
extern int g_45cef8[];

// FUNCTION 0x4205A0
int sub_4205a0(void)
{
    int p;
    int a;

    for (p = 0; p < 27; p++) {
        a = g_43f298[p];
        sub_42863d(g_43f308[p], g_43f378[p], a);
        g_45cef4[a * 7] = g_43f3e8[p];
        g_45cef8[a * 7] = g_43f458[p];
        g_45cef0[a * 7] = 0;
    }
    g_45ac80 = 0;
    sub_428721(26);
}
