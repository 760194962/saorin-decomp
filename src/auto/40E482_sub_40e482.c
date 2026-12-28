#include <windows.h>

// SYMBOL 0x41797E sub_41797e
// SYMBOL 0x42253A sub_42253a
// SYMBOL 0x422C0C sub_422c0c
// SYMBOL 0x422E8B sub_422e8b
// SYMBOL 0x43CE00 g_43ce00
// SYMBOL 0x43CE20 g_43ce20
// SYMBOL 0x43CE40 g_43ce40
// SYMBOL 0x45A2B4 g_45a2b4
// SYMBOL 0x45A764 g_45a764
// SYMBOL 0x45A768 g_45a768
// SYMBOL 0x45A8A0 g_45a8a0
// SYMBOL 0x45A8A8 g_45a8a8
// SYMBOL 0x45A8AC g_45a8ac
// SYMBOL 0x45A8B0 g_45a8b0
// SYMBOL 0x45AB88 g_45ab88
// SYMBOL 0x45AB9C g_45ab9c
// SYMBOL 0x45ADC8 g_45adc8
// SYMBOL 0x45B278 g_45b278

int sub_41797e();
int sub_42253a();
int sub_422c0c();
int sub_422e8b();
extern int g_43ce00[];
extern int g_43ce20[];
extern int g_43ce40[];
extern int g_45a2b4;
extern int g_45a764;
extern int g_45a768;
extern int g_45a8a0[];
extern int g_45a8a8[];
extern int g_45a8ac[];
extern int g_45a8b0[];
extern int g_45ab88[];
extern int g_45ab9c;
extern int g_45adc8[];
extern int g_45b278[];

// FUNCTION 0x40E482
int sub_40e482(int a1)
{
    int p;
    int a;
    int b;

    if (!g_45a2b4) {
        p = g_45ab9c;
    } else if (g_45a2b4 <= 6) {
        p = g_45a2b4;
    } else {
        p = 6;
    }
    if (g_45a8a0[g_45a768 * 5] % 6 == g_45a8a0[g_45a764 * 5] % 6) {
        g_45a8a8[g_45a764 * 5] = 1;
        g_45a8a8[g_45a768 * 5] = 1;
        g_45b278[a1] += 2;
        g_45adc8[a1] += g_45a8a0[g_45a764 * 5] % 6 + 1;
        sub_42253a();
        a = 1;
        g_45ab88[a1]++;
        sub_422c0c(a1);
    } else {
        sub_422e8b(a1);
        a = 0;
        if ((unsigned)((unsigned)sub_41797e(2) % 100) <= g_43ce00[p]) {
            g_45a8ac[g_45a764 * 5] = 1;
            g_45a8b0[g_45a764 * 5] = g_45a8a0[g_45a764 * 5];
        } else {
            g_45a8ac[g_45a764 * 5] = 0;
        }
        if ((unsigned)((unsigned)sub_41797e(2) % 100) <= g_43ce00[p]) {
            g_45a8ac[g_45a768 * 5] = 1;
            g_45a8b0[g_45a768 * 5] = g_45a8a0[g_45a768 * 5];
        } else {
            g_45a8ac[g_45a764 * 5] = 0;
        }
    }
    for (b = 0; b < 24; b++) {
        if ((unsigned)((unsigned)sub_41797e(2) % 100) >= g_43ce20[p]) {
            g_45a8ac[b * 5] = 0;
        }
    }
    for (b = 0; b < 24; b++) {
        if ((unsigned)((unsigned)sub_41797e(2) % 100) >= g_43ce40[p]) {
            g_45a8b0[b * 5] = (unsigned)sub_41797e(2) % 24;
        }
    }
    return a;
}
