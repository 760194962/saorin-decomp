#include <windows.h>

// SYMBOL 0x41797E sub_41797e
// SYMBOL 0x45A8A0 g_45a8a0
// SYMBOL 0x45A8A4 g_45a8a4
// SYMBOL 0x45A8A8 g_45a8a8
// SYMBOL 0x45A8AC g_45a8ac
// SYMBOL 0x45A8B0 g_45a8b0
// SYMBOL 0x45ADC8 g_45adc8
// SYMBOL 0x45ADCC g_45adcc
// SYMBOL 0x45B278 g_45b278
// SYMBOL 0x45B27C g_45b27c

int sub_41797e();
extern int g_45a8a0[];
extern int g_45a8a4[];
extern int g_45a8a8[];
extern int g_45a8ac[];
extern int g_45a8b0[];
extern int g_45adc8;
extern int g_45adcc;
extern int g_45b278;
extern int g_45b27c;

// FUNCTION 0x407774
int sub_407774(void)
{
    int p;
    int a[24];
    int b;

    for (b = 0; b < 24; b++) {
        a[b] = 0;
    }
    for (b = 0; b < 24; b++) {
        p = (unsigned)sub_41797e(2) % 24;
        if (a[p] == 1) {
            while (1) {
                p++;
                if (p >= 24) {
                    p = 0;
                }
                if (!a[p]) {
                    break;
                }
            }
        }
        a[p] = 1;
        g_45a8a0[b * 5] = p;
        g_45a8a4[b * 5] = 0;
        g_45a8a8[b * 5] = 0;
        g_45a8ac[b * 5] = 0;
        g_45a8b0[b * 5] = 0;
    }
    g_45b278 = 0;
    g_45b27c = 0;
    g_45adc8 = 0;
    g_45adcc = 0;
}
