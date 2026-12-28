#include <windows.h>

// SYMBOL 0x424850 sub_424850
// SYMBOL 0x43F298 g_43f298
// SYMBOL 0x45A220 g_45a220
// SYMBOL 0x45A250 g_45a250
// SYMBOL 0x45A6F0 g_45a6f0
// SYMBOL 0x45ABBC g_45abbc
// SYMBOL 0x45ABC0 g_45abc0
// SYMBOL 0x45CEF0 g_45cef0
// SYMBOL 0x45CEF4 g_45cef4
// SYMBOL 0x45CEF8 g_45cef8
// SYMBOL 0x45CF08 g_45cf08
// SYMBOL 0x45D0CC g_45d0cc
// SYMBOL 0x45D0E8 g_45d0e8
// SYMBOL 0x45D13C g_45d13c
// SYMBOL 0x45D158 g_45d158

int sub_424850();
extern int g_43f298[];
extern int g_45a250;
extern int g_45a6f0;
extern int g_45a220;
extern int g_45abbc;
extern int g_45abc0;
extern int g_45cef0[];
extern int g_45cef4[];
extern int g_45cef8[];
extern int g_45cf08[];
extern int g_45d0cc;
extern int g_45d0e8;
extern int g_45d13c;
extern int g_45d158;

// FUNCTION 0x420784
int sub_420784(void)
{
    int p;
    int a;

    for (p = 1; p < 17; p++) {
        g_45cef0[p * 7] = 0;
    }
    if (g_45abbc == 1) {
        for (p = 1; g_45a6f0 + 1 > p; p++) {
            g_45cef0[p * 7] = 1;
        }
        if (g_45a220 < g_45a6f0) {
            a = g_45a220 + 1;
            g_45cef0[a * 7] = 0;
            g_45cef0[(a + 8) * 7] = 1;
        }
    }
    if (!g_45abc0) {
        for (p = 17; p < 21; p++) {
            g_45cef0[p * 7] = 0;
        }
        for (p = 21; p < 26; p++) {
            g_45cef0[p * 7] = 0;
        }
    }
    if (g_45abc0 == 1) {
        for (p = 17; p < 21; p++) {
            g_45cef0[p * 7] = 1;
        }
        if (g_45a250 == 1) {
            g_45d0cc = 0;
        }
        if (g_45a250 == 2) {
            g_45d0e8 = 0;
        }
    } else if (g_45abc0 == 2) {
        for (p = 21; p < 26; p++) {
            g_45cef0[p * 7] = 1;
        }
        if (g_45a250 == 1) {
            g_45d13c = 0;
        }
        if (g_45a250 == 2) {
            g_45d158 = 0;
        }
    }
    for (p = 0; p < 27; p++) {
        a = g_43f298[p];
        if (g_45cef0[a * 7] == 1 && g_45cf08[a * 7]) {
            sub_424850(g_45cef4[a * 7], g_45cef8[a * 7], 0, 0, g_45cf08[a * 7]);
        }
    }
}
