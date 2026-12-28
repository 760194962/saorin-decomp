#include <windows.h>

// SYMBOL 0x4061CB sub_4061cb
// SYMBOL 0x423610 sub_423610
// SYMBOL 0x455DC8 g_455dc8
// SYMBOL 0x455DCC g_455dcc
// SYMBOL 0x455DD0 g_455dd0
// SYMBOL 0x455DD4 g_455dd4
// SYMBOL 0x455DD8 g_455dd8
// SYMBOL 0x455DDC g_455ddc
// SYMBOL 0x455DE0 g_455de0
// SYMBOL 0x455DE4 g_455de4
// SYMBOL 0x455DE8 g_455de8
// SYMBOL 0x455DEC g_455dec

int sub_4061cb();
int sub_423610();
extern int g_455dc8[];
extern int g_455dcc[];
extern int g_455dd0[];
extern int g_455dd4[];
extern int g_455dd8[];
extern int g_455ddc[];
extern int g_455de0[];
extern int g_455de4[];
extern int g_455de8[];
extern int g_455dec[];

// FUNCTION 0x405E55
int sub_405e55(int a1, int a2, int a3)
{
    int p;
    int a;
    int b;
    int c;
    int d;

    for (c = 0; c < 30; c++) {
        if (!g_455dc8[c * 10]) {
            b = sub_423610(a1, a2, 1, (int)g_455dc8 + c * 40);
            if (g_455dc8[c * 10]) {
                p = GlobalLock(g_455dc8[c * 10]);
                d = sub_4061cb(p, (int)&a);
                if (d) {
                    b = d;
                }
                g_455dcc[c * 10] = a;
                g_455dd0[c * 10] = g_455dcc[c * 10];
                g_455dd4[c * 10] = b;
                g_455dd8[c * 10] = b;
                g_455ddc[c * 10] = 0;
                g_455de0[c * 10] = 12;
                g_455de8[c * 10] = 0;
                g_455dec[c * 10] = 0;
                if (!a3) {
                    g_455de4[c * 10] = -1;
                } else {
                    g_455de4[c * 10] = a3;
                }
            }
            return c;
        }
    }
    return -1;
}
