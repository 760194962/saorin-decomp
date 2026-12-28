#include <windows.h>

// SYMBOL 0x45CEF0 g_45cef0
// SYMBOL 0x45CF04 g_45cf04
// SYMBOL 0x45CF08 g_45cf08

extern int g_45cef0[];
extern int g_45cf04[];
extern int g_45cf08[];

// FUNCTION 0x428721
int sub_428721(int a1)
{
    if (a1 < 30 && g_45cf04[a1 * 7]) {
        GlobalUnlock(g_45cf04[a1 * 7]);
        GlobalFree(g_45cf04[a1 * 7]);
        g_45cf04[a1 * 7] = 0;
        g_45cf08[a1 * 7] = 0;
        g_45cef0[a1 * 7] = 0;
    }
}
