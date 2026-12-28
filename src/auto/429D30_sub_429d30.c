#include <windows.h>

// SYMBOL 0x40586A sub_40586a
// SYMBOL 0x4059B6 cd_stop
// SYMBOL 0x405B8D sub_405b8d
// SYMBOL 0x40DD10 sub_40dd10
// SYMBOL 0x40DDE8 sub_40dde8
// SYMBOL 0x40DEC0 sub_40dec0
// SYMBOL 0x41BEF1 sub_41bef1
// SYMBOL 0x41BF07 sub_41bf07
// SYMBOL 0x41E7E0 sub_41e7e0
// SYMBOL 0x426448 sub_426448
// SYMBOL 0x4265B4 sub_4265b4
// SYMBOL 0x453A68 g_453a68
// SYMBOL 0x453A98 g_453a98
// SYMBOL 0x453AC8 g_453ac8
// SYMBOL 0x453AF8 g_453af8
// SYMBOL 0x459EBC g_459ebc
// SYMBOL 0x45A2B8 g_money
// SYMBOL 0x45A71C g_45a71c
// SYMBOL 0x45A75C g_45a75c
// SYMBOL 0x45A760 g_45a760
// SYMBOL 0x45A76C g_45a76c
// SYMBOL 0x45A88C g_45a88c
// SYMBOL 0x45A890 g_45a890
// SYMBOL 0x45AAA0 g_45aaa0
// SYMBOL 0x45AAA4 g_45aaa4
// SYMBOL 0x45AAA8 g_45aaa8
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4
// SYMBOL 0x45ABC8 g_45abc8
// SYMBOL 0x45AE14 g_bets

int sub_40586a();
int cd_stop();
int sub_405b8d();
int sub_40dd10();
int sub_40dde8();
int sub_40dec0();
int sub_41bef1();
int sub_41bf07();
int sub_41e7e0();
int sub_426448();
int sub_4265b4();
extern int g_453a68[];
extern int g_453a98[];
extern int g_453ac8[];
extern int g_453af8[];
extern int g_459ebc;
extern int g_money;
extern int g_45a71c;
extern int g_45a75c;
extern int g_45a760;
extern int g_45a76c;
extern int g_45a88c;
extern int g_45a890;
extern int g_45aaa0;
extern int g_45aaa4;
extern int g_45aaa8;
extern int g_45ab74;
extern int g_45aba8;
extern int g_45abc4;
extern int g_45abc8;
extern int g_bets[];

// FUNCTION 0x429D30
int sub_429d30(void)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    unsigned char f;
    int h;
    int j;
    int i;
    int k;
    int g;
    unsigned char l;

    sub_40586a(g_459ebc, 21);
    sub_4265b4(0);
    g_45a71c = 0;
    i = g_45a71c;
    j = i;
    g_45abc8 = 1;
    p = 1;
    b = 0;
    d = 0;
    while (1) {
        if (g_45ab74 == 9) {
            break;
        }
        sub_426448((int)&h, (int)&f, (int)&l);
        k = g_45a890;
        a = g_45a88c;
        k = g_45aba8 * k / g_45a75c;
        a = g_45abc4 * a / g_45a760;
        if (g != k || c != a) {
            g = k;
            c = a;
            for (e = 0; e < 11; e++) {
                if (g_453a68[e] <= k && (g_453ac8[e] >= k && (g_453a98[e] <= a && g_453af8[e] >= a))) {
                    j = e;
                    break;
                }
            }
            if (e == 11) {
                j = 10000;
            }
        }
        if (f & 32) {
            if (!b || sub_41bf07(200, b) == 1) {
                if (g_45a71c == 10) {
                    sub_405b8d(g_45aaa8, 0);
                    Sleep(1000);
                    break;
                } else if (g_45a71c <= 9 && ((unsigned)g_bets[g_45a71c * 2] < 20 && (unsigned)g_money > 0)) {
                    g_bets[g_45a71c * 2]++;
                    sub_40dde8();
                    g_money--;
                    sub_40dec0();
                    sub_405b8d(g_45aaa4, 0);
                    p = 1;
                }
                if (!b) {
                    sub_41bef1((int)&b);
                }
            }
        } else {
            b = 0;
        }
        if (f & 16) {
            if (!d || sub_41bf07(200, d) == 1) {
                if (g_45a71c <= 9) {
                    if ((unsigned)g_bets[g_45a71c * 2] > 0) {
                        g_bets[g_45a71c * 2]--;
                        sub_40dde8();
                        g_money++;
                        sub_40dec0();
                        sub_405b8d(g_45aaa4, 0);
                        p = 1;
                    }
                } else if (g_45a71c == 10) {
                }
                if (!d) {
                    sub_41bef1((int)&d);
                }
            }
        } else {
            d = 0;
        }
        if (l & 1) {
            if (j > 10) {
                j = 0;
            } else if (!j) {
                j = 9;
            } else if (j != 10) {
                j--;
            }
            sub_405b8d(g_45aaa0, 0);
        }
        if (l & 4) {
            if (j > 10) {
                j = 0;
            } else if (j == 9) {
                j = 0;
            } else if (j != 10) {
                j++;
            }
            sub_405b8d(g_45aaa0, 0);
        }
        if (l & 8) {
            if (j > 10) {
                j = 0;
            } else if (j >= 5 && j <= 9) {
                j -= 5;
            } else if (j >= 0 && j <= 4) {
                j = 10;
            }
            sub_405b8d(g_45aaa0, 0);
        }
        if (l & 2) {
            if (j > 10) {
                j = 0;
            } else if (j >= 0 && j <= 4) {
                j += 5;
            } else if (j == 10) {
                j = 0;
            }
            sub_405b8d(g_45aaa0, 0);
        }
        if (i != j) {
            p = 1;
        }
        if (g_45a76c == 1) {
            p = 1;
            g_45a76c = 0;
            sub_40dec0();
            sub_40dde8();
            sub_40dd10();
        }
        if (p == 1) {
            p = 0;
            g_45a71c = j;
            i = j;
            sub_41e7e0();
        }
    }
    g_45abc8 = 0;
    cd_stop(g_459ebc);
}
