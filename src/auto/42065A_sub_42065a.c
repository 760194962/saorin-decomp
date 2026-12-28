#include <windows.h>

// SYMBOL 0x42863D sub_42863d
// SYMBOL 0x428721 sub_428721
// SYMBOL 0x45D1C8 g_45d1c8
// SYMBOL 0x45D1CC g_45d1cc
// SYMBOL 0x45D1D0 g_45d1d0

int sub_42863d();
int sub_428721();
extern int g_45d1c8;
extern int g_45d1cc;
extern int g_45d1d0;

// FUNCTION 0x42065A
int sub_42065a(int a1)
{
    if (!a1) {
        sub_42863d(314, 218, 26);
        g_45d1cc = 24;
        g_45d1d0 = 24;
        g_45d1c8 = 1;
        return;
    }
    sub_428721(26);
}
