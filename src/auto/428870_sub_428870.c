#include <windows.h>

// SYMBOL 0x424850 sub_424850
// SYMBOL 0x45CEF0 g_45cef0
// SYMBOL 0x45CEF4 g_45cef4
// SYMBOL 0x45CEF8 g_45cef8
// SYMBOL 0x45CF08 g_45cf08

int sub_424850();
extern int g_45cef0[];
extern int g_45cef4[];
extern int g_45cef8[];
extern int g_45cf08[];

// FUNCTION 0x428870
int sub_428870(void)
{
    int p;

    for (p = 0; p < 30; p++) {
        if (g_45cef0[p * 7] == 1 && g_45cf08[p * 7]) {
            sub_424850(g_45cef4[p * 7], g_45cef8[p * 7], 0, 0, g_45cf08[p * 7]);
        }
    }
}
