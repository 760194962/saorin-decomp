#include <windows.h>

// SYMBOL 0x4070F9 sub_4070f9
// SYMBOL 0x4072E4 sub_4072e4
// SYMBOL 0x4098CC sub_4098cc
// SYMBOL 0x41DD7A sub_41dd7a
// SYMBOL 0x41F7D0 str_printf
// SYMBOL 0x423BD0 sub_423bd0
// SYMBOL 0x423C3E sub_423c3e
// SYMBOL 0x424C2C sub_424c2c
// SYMBOL 0x426448 sub_426448
// SYMBOL 0x4265B4 sub_4265b4
// SYMBOL 0x456510 g_456510
// SYMBOL 0x456514 g_456514
// SYMBOL 0x456518 g_456518
// SYMBOL 0x45651C g_45651c
// SYMBOL 0x45A75C g_45a75c
// SYMBOL 0x45A760 g_45a760
// SYMBOL 0x45A76C g_45a76c
// SYMBOL 0x45A88C g_45a88c
// SYMBOL 0x45A890 g_45a890
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4
// SYMBOL 0x45C938 g_45c938
// SYMBOL 0x45C93C g_45c93c

int sub_4070f9();
int sub_4072e4();
int sub_4098cc();
int sub_41dd7a();
int str_printf();
int sub_423bd0();
int sub_423c3e();
int sub_424c2c();
int sub_426448();
int sub_4265b4();
extern int pad0, pad1, pad2, pad3, pad4;     // moves the symbols that follow in the compiler's memory
extern int g_456510;
extern int g_456514;
extern int g_456518;
extern int g_45651c;
extern int g_45a75c;
extern int g_45a760;
extern int g_45a76c;
extern int g_45a88c;
extern int g_45a890;
extern int g_45ab74;
extern int g_45aba8;
extern int g_45abc4;
extern int g_45c938;
extern int g_45c93c;

// FUNCTION 0x41D90D
int sub_41d90d(int a1, int a2, int a3, int a4, int a5, int a6)
{
    int p;
    int a;
    int b[13];
    int c;
    unsigned char d;
    int e;
    int f;
    int g;
    unsigned char h;

    switch (a6) {
    case 0:
        e = a1;
        break;
    case 1:
        e = a1 * 2 + 1;
        break;
    default:
        e = a1;
        break;
    }
    str_printf((int)b, a3, e);
    sub_41dd7a(a2, (int)b, 0);
    sub_4265b4(0);
    p = 1;
    while (1) {
        if (g_45ab74 == 9) {
            break;
        }
        sub_426448((int)&f, (int)&d, (int)&h);
        g = g_45aba8 * g_45a890 / g_45a75c;
        a = g_45abc4 * g_45a88c / g_45a760;
        if (g >= 0 && (g <= 639 && (a >= 0 && a <= 63))) {
            d = d | 1;
        }
        if (g >= 0 && (g <= 639 && (a >= 416 && a <= 479))) {
            d = d | 4;
        }
        if (g >= 0 && (g <= 63 && (a >= 0 && a <= 479))) {
            d = d | 8;
        }
        if (g >= 576 && (g <= 639 && (a >= 0 && a <= 479))) {
            d = d | 2;
        }
        if (h & 32) {
            if (!a5) {
                break;
            } else if (a4 - 1 <= a1) {
                a1 = a4 - 1;
                break;
            } else {
                a1++;
                sub_4098cc(5);
                sub_423bd0();
                sub_424c2c();
                switch (a6) {
                case 0:
                    e = a1;
                    break;
                case 1:
                    e = a1 * 2 + 1;
                    break;
                default:
                    e = a1;
                    break;
                }
                str_printf((int)b, a3, e);
                sub_41dd7a(a2, (int)b, 0);
                sub_4265b4(0);
            }
        }
        if (h & 16) {
            break;
        }
        if (d & 1) {
            for (c = 0; c < 16; c++) {
                if (g_45c93c < g_456514) {
                    g_45c93c++;
                    p = 1;
                } else {
                    break;
                }
            }
        }
        if (d & 4) {
            for (c = 0; c < 16; c++) {
                if (g_45c93c > g_456518) {
                    g_45c93c--;
                    p = 1;
                } else {
                    break;
                }
            }
        }
        if (d & 8) {
            for (c = 0; c < 16; c++) {
                if (g_45c938 < g_45651c) {
                    g_45c938++;
                    p = 1;
                } else {
                    break;
                }
            }
        }
        if (d & 2) {
            for (c = 0; c < 16; c++) {
                if (g_45c938 > g_456510) {
                    g_45c938--;
                    p = 1;
                } else {
                    break;
                }
            }
        }
        if (g_45a76c == 1) {
            g_45a76c = 0;
            p = 1;
        }
        if (p == 1) {
            p = 0;
            sub_423bd0();
            sub_4072e4();
            sub_423c3e();
            sub_424c2c();
        }
    }
    sub_4070f9(0);
    sub_4098cc(5);
    sub_423bd0();
    sub_424c2c();
    g_45ab74 = 10;
    return a1;
}
