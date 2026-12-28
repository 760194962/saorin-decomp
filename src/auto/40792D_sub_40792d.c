#include <windows.h>

// SYMBOL 0x405B8D sub_405b8d
// SYMBOL 0x405FD6 sub_405fd6
// SYMBOL 0x40DFF0 sub_40dff0
// SYMBOL 0x41F3C0 sub_41f3c0
// SYMBOL 0x4229A8 sub_4229a8
// SYMBOL 0x426448 sub_426448
// SYMBOL 0x4265B4 sub_4265b4
// SYMBOL 0x42A6A3 sub_42a6a3
// SYMBOL 0x45A6E4 g_45a6e4
// SYMBOL 0x45A774 g_45a774
// SYMBOL 0x45A880 g_45a880
// SYMBOL 0x45A888 g_45a888
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45AB9C g_45ab9c
// SYMBOL 0x45ADC8 g_45adc8
// SYMBOL 0x45ADCC g_45adcc
// SYMBOL 0x45B278 g_45b278
// SYMBOL 0x45B27C g_45b27c
// SYMBOL 0x45B28C g_45b28c

int sub_405b8d();
int sub_405fd6();
int sub_40dff0();
int sub_41f3c0();
int sub_4229a8();
int sub_426448();
int sub_4265b4();
int sub_42a6a3();
extern int pad0;     // moves the symbols that follow in the compiler's memory
extern int g_45a6e4;
extern int g_45a774;
extern int g_45a880;
extern int g_45a888;
extern int g_45ab74;
extern int g_45ab9c;
extern int g_45adc8;
extern int g_45adcc;
extern int g_45b27c;
extern int g_45b278;
extern int g_45b28c;

// FUNCTION 0x40792D
int sub_40792d(void)
{
    int p;
    int a[1];
    int b;
    int c;
    int d;
    unsigned char e;

    if (!g_45a774) {
        if (g_45b278 > g_45b27c) {
            g_45a888 = 1;
            g_45b28c = 0;
            a[0] = sub_41f3c0(2, 0);
        } else {
            g_45a888 = 2;
            g_45b28c = 1;
            a[0] = sub_41f3c0(3, 0);
        }
    } else if (g_45adcc < g_45adc8) {
        g_45a888 = 1;
        g_45b28c = 0;
        a[0] = sub_41f3c0(2, 0);
    } else {
        g_45a888 = 2;
        g_45b28c = 1;
        a[0] = sub_41f3c0(3, 0);
    }
    g_45a6e4 = 8;
    sub_405b8d(a[0], 0);
    for (b = 0; b < 9; b += 2) {
        sub_40dff0();
        g_45a6e4 -= 2;
    }
    g_45a6e4 += 2;
    sub_4265b4(0);
    p = 0;
    while (1) {
        if (g_45ab74 == 9) {
            break;
        }
        sub_426448((int)&d, (int)&c, (int)&e);
        p |= sub_42a6a3();
        if (p == 1) {
            p = 0;
            sub_40dff0();
        }
        if (e & 32) {
            break;
        }
    }
    g_45a6e4 -= 2;
    for (b = 0; b < 9; b += 2) {
        g_45a6e4 += 2;
        sub_40dff0();
    }
    sub_4229a8();
    if (g_45a888 == 1) {
        g_45a880++;
        g_45ab9c++;
    }
    g_45a888 = 0;
    for (b = 0; b < 1; b++) {
        sub_405fd6(a[b]);
    }
}
