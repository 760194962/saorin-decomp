#include <windows.h>

// SYMBOL 0x428721 sub_428721
// SYMBOL 0x45CEFC g_45cefc
// SYMBOL 0x45CF00 g_45cf00
// SYMBOL 0x45CF04 g_45cf04
// SYMBOL 0x45CF08 g_45cf08

int sub_428721();
extern int g_45cefc[];
extern int g_45cf00[];
extern int g_45cf04[];
extern int g_45cf08[];

// FUNCTION 0x42863D
int sub_42863d(int a1, int a2, int a3)
{
    if (a3 < 30) {
        sub_428721(a3);
        g_45cefc[a3 * 7] = a1;
        g_45cf00[a3 * 7] = a2;
        g_45cf04[a3 * 7] = GlobalAlloc(8258, g_45cf00[a3 * 7] * g_45cefc[a3 * 7] + 4);
        g_45cf08[a3 * 7] = GlobalLock(g_45cf04[a3 * 7]);
        *(short *)g_45cf08[a3 * 7] = a1;
        *(short *)(g_45cf08[a3 * 7] + 2) = a2;
    }
}
