#include <windows.h>

// SYMBOL 0x41797E sub_41797e
// SYMBOL 0x45A2C4 g_45a2c4
// SYMBOL 0x45A764 g_45a764
// SYMBOL 0x45A768 g_45a768
// SYMBOL 0x45A8A0 g_45a8a0
// SYMBOL 0x45A8A4 g_45a8a4
// SYMBOL 0x45A8A8 g_45a8a8
// SYMBOL 0x45A8AC g_45a8ac
// SYMBOL 0x45A8B0 g_45a8b0

int sub_41797e();
extern int g_45a2c4;
extern int g_45a764;
extern int g_45a768;
extern int g_45a8a0[];
extern int g_45a8a4[];
extern int g_45a8a8[];
extern int g_45a8ac[];
extern int g_45a8b0[];

// FUNCTION 0x41961A
int sub_41961a(int a1)
{
    int p;
    int a;
    int b;
    int c[6];
    int d;
    int e[144];
    int f;
    int g;
    int h[24];

    for (f = 0; f < 6; f++) {
        for (g = 0; g < 4; g++) {
            *(int *)((char *)e + (f * 96 + g * 4)) = 0;
        }
    }
    for (f = 0; f < 6; f++) {
        c[f] = 0;
    }
    for (f = 0; f < 24; f++) {
        if (g_45a8a8[f * 5] == 1 || g_45a8a4[f * 5] == 1) {
            h[f] = 0;
        } else {
            h[f] = 1;
        }
    }
    for (f = 0; f < 24; f++) {
        if (!g_45a8a8[f * 5] && (!g_45a8a4[f * 5] && g_45a8ac[f * 5] == 1)) {
            h[f] = 2;
            d = g_45a8b0[f * 5] % 6;
            b = c[d];
            *(int *)((char *)e + (d * 96 + b * 4)) = f;
            c[d]++;
        }
    }
    a = 0;
    for (f = 0; f < 6; f++) {
        if (c[f] >= 2) {
            a = 1;
            break;
        }
    }
    p = 2;
    for (f = 0; f < 24; f++) {
        if (h[f] == 1) {
            p = 1;
            break;
        }
    }
    switch (a1) {
    case 1:
        if (a == 1) {
            d = (unsigned)sub_41797e(2) % 6;
            while (1) {
                if (c[d] >= 2) {
                    g_45a764 = *(int *)((char *)e + (d * 96 + (unsigned)sub_41797e(2) % c[d] * 4));
                    break;
                }
                d++;
                if (d >= 6) {
                    d = 0;
                }
            }
        } else {
            d = (unsigned)sub_41797e(2) % 24;
            while (1) {
                if (h[d] == p) {
                    g_45a764 = d;
                    break;
                }
                d++;
                if (d >= 24) {
                    d = 0;
                }
            }
        }
        return;
    case 2:
        d = g_45a8a0[g_45a764 * 5] % 6;
        if (c[d] >= 1) {
            g_45a2c4 = 1;
            g_45a768 = *(int *)((char *)e + (d * 96 + (unsigned)sub_41797e(2) % c[d] * 4));
        } else {
            g_45a2c4 = 0;
            d = (unsigned)sub_41797e(2) % 24;
            while (1) {
                if (h[d] == p) {
                    g_45a768 = d;
                    break;
                }
                d++;
                if (d >= 24) {
                    d = 0;
                }
            }
        }
        return;
    }
}
