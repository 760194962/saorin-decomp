#include <windows.h>

// SYMBOL 0x45CEF0 g_45cef0
// SYMBOL 0x45CF04 g_45cf04
// SYMBOL 0x45CF08 g_45cf08

extern int g_45cef0[];
extern int g_45cf04[];
extern int g_45cf08[];

// FUNCTION 0x4287BD
int sub_4287bd(void)
{
    int p;

    for (p = 0; p < 30; p++) {
        if (g_45cf04[p * 7]) {
            GlobalUnlock(g_45cf04[p * 7]);
            GlobalFree(g_45cf04[p * 7]);
            g_45cf04[p * 7] = 0;
            g_45cf08[p * 7] = 0;
            g_45cef0[p * 7] = 0;
        }
    }
}
