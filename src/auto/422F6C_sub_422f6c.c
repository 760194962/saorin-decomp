#include <windows.h>

// SYMBOL 0x405B8D sub_405b8d
// SYMBOL 0x40DFF0 sub_40dff0
// SYMBOL 0x41797E sub_41797e
// SYMBOL 0x42261A sub_42261a
// SYMBOL 0x426448 sub_426448
// SYMBOL 0x4265B4 sub_4265b4
// SYMBOL 0x42890E sub_42890e
// SYMBOL 0x42A5EE sub_42a5ee
// SYMBOL 0x42A6A3 sub_42a6a3
// SYMBOL 0x450670 g_450670
// SYMBOL 0x456550 g_456550
// SYMBOL 0x456554 g_456554
// SYMBOL 0x45A2AC g_45a2ac
// SYMBOL 0x45A2B4 g_45a2b4
// SYMBOL 0x45A75C g_45a75c
// SYMBOL 0x45A760 g_45a760
// SYMBOL 0x45A76C g_45a76c
// SYMBOL 0x45A88C g_45a88c
// SYMBOL 0x45A890 g_45a890
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABB4 g_45abb4
// SYMBOL 0x45ABC4 g_45abc4
// SYMBOL 0x45ACA4 g_45aca4
// SYMBOL 0x45ADEC g_45adec
// SYMBOL 0x45B294 g_45b294
// SYMBOL 0x45CF0C g_45cf0c

int sub_405b8d();
int sub_40dff0();
int sub_41797e();
int sub_42261a();
int sub_426448();
int sub_4265b4();
int sub_42890e();
int sub_42a5ee();
int sub_42a6a3();
extern int g_450670[];
extern int g_456550;
extern int g_456554;
extern int g_45a2ac;
extern int g_45a2b4;
extern int g_45a75c;
extern int g_45a760;
extern int g_45a76c;
extern int g_45a88c;
extern int g_45a890;
extern int g_45ab74;
extern int g_45aba8;
extern int g_45abb4;
extern int g_45abc4;
extern int g_45aca4;
extern int g_45adec;
extern int g_45b294;
extern int g_45cf0c;

// FUNCTION 0x422F6C
int sub_422f6c(void)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    unsigned char g;

    c = 0;
    sub_4265b4(0);
    g_45abb4 = 0;
    sub_42890e(1);
    g_45cf0c = 1;
    g_456554 = 0;
    sub_42a5ee(3, 1);
    b = 3;
    g_456550 = g_450670[(unsigned)sub_41797e(2) % 21];
    p = 1;
    while (1) {
        sub_426448((int)&e, (int)&d, (int)&g);
        f = g_45aba8 * g_45a890 / g_45a75c;
        a = g_45abc4 * g_45a88c / g_45a760;
        p |= sub_42261a();
        p |= sub_42a6a3();
        if (g_45abb4 == 1) {
            sub_42a5ee(0, 0);
        } else {
            sub_42a5ee(0, 1);
        }
        if (g_45a76c == 1) {
            p = 1;
            g_45a76c = 0;
        }
        if (p == 1) {
            sub_40dff0();
            p = 0;
        }
        if (g_45abb4 == 1 && b != 1) {
            sub_42a5ee(1, 0);
            b = 1;
            g_45aca4 = 10000;
            p = 1;
        }
        if (b != 3 && (f >= 490 && (f <= 590 && (a >= 130 && a <= 230)))) {
            sub_42a5ee(2, 0);
            b = 2;
            g_45aca4 = 24;
            p = 1;
        }
        if (g & 32) {
            if (!g_45abb4) {
                g_45a2ac = 1;
            }
            g_45abb4 = 0;
            if (f >= 490 && (f <= 590 && (a >= 130 && a <= 230))) {
                c = 1;
                g_45a2b4++;
            }
        }
        if (g_45b294 == 1) {
            if (c == 1) {
                c = 0;
                sub_42890e(1);
                g_456554 = 0;
                g_456550 = g_450670[(unsigned)sub_41797e(2) % 21];
                sub_42a5ee(3, 1);
                b = 3;
                sub_405b8d(g_45adec, 0);
            } else {
                break;
            }
        }
        if (g_45ab74 == 9) {
            break;
        }
    }
    g_45cf0c = 0;
    sub_42a5ee(1, 0);
    sub_40dff0();
    sub_4265b4(0);
}
