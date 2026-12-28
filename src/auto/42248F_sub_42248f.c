#include <windows.h>

// SYMBOL 0x424850 sub_424850
// SYMBOL 0x450558 g_450558
// SYMBOL 0x45CEF0 g_45cef0
// SYMBOL 0x45CEF4 g_45cef4
// SYMBOL 0x45CEF8 g_45cef8
// SYMBOL 0x45CF08 g_45cf08

int sub_424850();
extern int g_450558[];
extern int g_45cef0[];
extern int g_45cef4[];
extern int g_45cef8[];
extern int g_45cf08[];

// FUNCTION 0x42248F
int sub_42248f(void)
{
    int p;
    int a;

    for (p = 0; p < 2; p++) {
        a = g_450558[p];
        if (g_45cef0[a * 7] == 1 && g_45cf08[a * 7]) {
            sub_424850(g_45cef4[a * 7], g_45cef8[a * 7], 0, 0, g_45cf08[a * 7]);
        }
    }
}
