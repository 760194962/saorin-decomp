#include <windows.h>

// SYMBOL 0x404FE1 sub_404fe1
// SYMBOL 0x405B8D sub_405b8d
// SYMBOL 0x405FD6 sub_405fd6
// SYMBOL 0x40DEC0 sub_40dec0
// SYMBOL 0x41A561 sub_41a561
// SYMBOL 0x41BEF1 sub_41bef1
// SYMBOL 0x41BF07 sub_41bf07
// SYMBOL 0x41E7E0 sub_41e7e0
// SYMBOL 0x426448 sub_426448
// SYMBOL 0x4265B4 sub_4265b4
// SYMBOL 0x43D7E8 g_43d7e8
// SYMBOL 0x43D7F8 g_43d7f8
// SYMBOL 0x43E338 g_43e338
// SYMBOL 0x45A2B8 g_money
// SYMBOL 0x45AAA4 g_45aaa4
// SYMBOL 0x45AAE0 g_45aae0
// SYMBOL 0x45AAE4 g_45aae4
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45ACAC g_45acac
// SYMBOL 0x45AE10 g_45ae10
// SYMBOL 0x45AE14 g_bets

int sub_404fe1();
int sub_405b8d();
int sub_405fd6();
int sub_40dec0();
int sub_41a561();
int sub_41bef1();
int sub_41bf07();
int sub_41e7e0();
int sub_426448();
int sub_4265b4();
extern int pad0, pad1, pad2;     // moves the symbols that follow in the compiler's memory
extern int g_43d7f8[];
extern int g_43e338[];
extern int g_money;
extern int g_43d7e8[];
extern int g_45aaa4;
extern int g_45aae0;
extern int g_45aae4;
extern int g_45ab74;
extern int g_45acac;
extern int g_45ae10[];
extern int g_bets[];

// FUNCTION 0x41A266
int sub_41a266(void)
{
    int p;
    int a;
    int b[1];
    int c;
    int d;
    unsigned char e;
    int f;
    int g;
    int h;

    c = g_money;
    for (d = 0; d < 9; d++) {
        if (!g_45acac) {
            g_45acac = 1;
        } else {
            g_45acac = 0;
        }
        sub_41e7e0();
        Sleep(50);
    }
    g = *(int *)((char *)g_43e338 + (g_45aae0 * 20 + g_45aae4 * 4));
    if (g_bets[g * 2]) {
        b[0] = sub_404fe1(10, 1);
        sub_405b8d(b[0], 0);
        sub_4265b4(0);
        sub_41bef1((int)&p);
        while (1) {
            sub_426448((int)&f, (int)&e, (int)&h);
            if (e & 32) {
                break;
            }
            if (e & 16) {
                break;
            }
            if (g_45ab74 == 9) {
                break;
            }
            if (sub_41bf07(p, 5000)) {
                break;
            }
        }
        a = g_bets[g * 2] * g_45ae10[g * 2] + g_money;
        if ((unsigned)a > 0xf423f) {
            a = 0xf423f;
        }
        sub_4265b4(0);
        while (1) {
            sub_426448((int)&f, (int)&e, (int)&h);
            if (e & 32) {
                break;
            }
            if (e & 16) {
                break;
            }
            if (g_45ab74 == 9) {
                break;
            }
            if (a == g_money) {
                break;
            }
            g_money++;
            sub_40dec0();
            sub_41e7e0();
            sub_405b8d(g_45aaa4, 0);
        }
        g_money = a;
        for (d = 0; d < 10; d++) {
            g_bets[d * 2] = 0;
        }
        sub_40dec0();
        sub_41e7e0();
        Sleep(200);
        for (d = 0; d < 1; d++) {
            sub_405fd6(b[d]);
        }
    }
    g_45acac = 0;
    sub_41e7e0();
    for (d = 0; d < 3; d++) {
        if (g_45ab74 == 9) {
            return;
        }
        if (!g_43d7f8[d] && ((unsigned)g_43d7e8[d] > c && (unsigned)g_43d7e8[d] <= g_money)) {
            sub_41a561(d);
            g_43d7f8[d] = 1;
        }
    }
}
