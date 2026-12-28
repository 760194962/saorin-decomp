#include <windows.h>

// SYMBOL 0x41342A sub_41342a
// SYMBOL 0x43D000 g_43d000
// SYMBOL 0x43D010 g_43d010
// SYMBOL 0x43D020 g_43d020
// SYMBOL 0x43D038 g_43d038
// SYMBOL 0x45A250 g_45a250
// SYMBOL 0x45A264 g_45a264
// SYMBOL 0x45A298 g_45a298
// SYMBOL 0x45AAF4 g_45aaf4
// SYMBOL 0x45ABC0 g_45abc0
// SYMBOL 0x45B290 g_45b290

int sub_41342a();
extern int pad0, pad1, pad2, pad3, pad4;     // moves the symbols that follow in the compiler's memory
extern int g_43d000[];
extern int g_43d010[];
extern int g_43d020[];
extern int g_43d038[];
extern int g_45a250;
extern int g_45a264;
extern int g_45a298;
extern int g_45aaf4;
extern int g_45abc0;
extern int g_45b290;

// FUNCTION 0x4117BC
int sub_4117bc(void)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;

    if (!g_45abc0) {
        return;
    }
    if (g_45abc0 == 1) {
        a = g_45a264;
        for (c = 0; c < 4; c++) {
            p = 0;
            if (!c && g_45a250 == 1) {
                p = 1;
            }
            if (c == 1 && g_45a250 == 2) {
                p = 1;
            }
            if (!p) {
                if (c == g_45b290) {
                    if (g_45a298 == 1) {
                        d = 2;
                    } else {
                        d = 0;
                    }
                } else {
                    d = 1;
                }
                if ((unsigned)(d + 14) < *(int *)a) {
                    b = *(int *)(a + d * 4 + 60);
                    e = (unsigned)b / 2 * 2 + g_45a264;
                    sub_41342a(g_43d000[c], g_43d010[c], e, 0, 0, g_45aaf4, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
                }
            }
        }
        return;
    }
    if (g_45abc0 == 2) {
        a = g_45a264;
        for (c = 0; c < 5; c++) {
            p = 0;
            if (!c && g_45a250 == 1) {
                p = 1;
            }
            if (c == 1 && g_45a250 == 2) {
                p = 1;
            }
            if (!p) {
                if (c == g_45b290) {
                    if (g_45a298 == 1) {
                        d = 2;
                    } else {
                        d = 0;
                    }
                } else {
                    d = 1;
                }
                if ((unsigned)(d + 14) < *(int *)a) {
                    b = *(int *)(a + d * 4 + 60);
                    e = (unsigned)b / 2 * 2 + g_45a264;
                    sub_41342a(g_43d020[c], g_43d038[c], e, 0, 0, g_45aaf4, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
                }
            }
        }
    }
}
