#include <windows.h>

// SYMBOL 0x405B8D sub_405b8d
// SYMBOL 0x40DFF0 sub_40dff0
// SYMBOL 0x41BEF1 sub_41bef1
// SYMBOL 0x41BF07 sub_41bf07
// SYMBOL 0x42253A sub_42253a
// SYMBOL 0x422F6C sub_422f6c
// SYMBOL 0x426448 sub_426448
// SYMBOL 0x4265B4 sub_4265b4
// SYMBOL 0x42A6A3 sub_42a6a3
// SYMBOL 0x43D5F8 g_43d5f8
// SYMBOL 0x43D660 g_43d660
// SYMBOL 0x43D6C8 g_43d6c8
// SYMBOL 0x43D730 g_43d730
// SYMBOL 0x45A2B4 g_45a2b4
// SYMBOL 0x45A75C g_45a75c
// SYMBOL 0x45A760 g_45a760
// SYMBOL 0x45A76C g_45a76c
// SYMBOL 0x45A88C g_45a88c
// SYMBOL 0x45A890 g_45a890
// SYMBOL 0x45A8A4 g_45a8a4
// SYMBOL 0x45A8A8 g_45a8a8
// SYMBOL 0x45AB68 g_45ab68
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4
// SYMBOL 0x45ACA4 g_45aca4
// SYMBOL 0x45ADE0 g_45ade0
// SYMBOL 0x45ADE4 g_45ade4
// SYMBOL 0x45ADEC g_45adec

int sub_405b8d();
int sub_40dff0();
int sub_41bef1();
int sub_41bf07();
int sub_42253a();
int sub_422f6c();
int sub_426448();
int sub_4265b4();
int sub_42a6a3();
extern int g_43d5f8[];
extern int g_43d660[];
extern int g_43d6c8[];
extern int g_43d730[];
extern int g_45a2b4;
extern int g_45a75c;
extern int g_45a760;
extern int g_45a76c;
extern int g_45a88c;
extern int g_45a890;
extern int g_45a8a4[];
extern int g_45a8a8[];
extern int g_45ab68;
extern int g_45ab74;
extern int g_45aba8;
extern int g_45abc4;
extern int g_45aca4;
extern int g_45ade0;
extern int g_45ade4;
extern int g_45adec;

// FUNCTION 0x419150
int sub_419150(void)
{
    int p;
    int b;
    int a;
    int c;
    int d;
    int e;
    int f;
    unsigned char g;
    int h;
    int i;
    int j;
    int l;
    int k;
    int m;
    unsigned char n;

    sub_4265b4(0);
    k = g_45aca4;
    l = k;
    g_45ab68 = 1;
    p = 1;
    c = 0;
    f = c;
    h = f;
    e = h;
    while (1) {
        if (g_45ab74 == 9) {
            break;
        }
        sub_426448((int)&j, (int)&g, (int)&n);
        m = g_45aba8 * g_45a890 / g_45a75c;
        a = g_45abc4 * g_45a88c / g_45a760;
        if (m != i || a != b) {
            i = m;
            b = a;
            for (d = 0; d < 25; d++) {
                if (g_43d5f8[d] <= m && (g_43d6c8[d] >= m && (g_43d660[d] <= a && g_43d730[d] >= a))) {
                    l = d;
                    break;
                }
            }
            if (d == 25) {
                l = 10000;
            }
        }
        if (n & 32) {
            if (l == 24) {
                sub_405b8d(g_45adec, 0);
                g_45a2b4++;
                sub_422f6c();
            } else if (l <= 23 && (!g_45a8a8[l * 5] && !g_45a8a4[l * 5])) {
                sub_405b8d(g_45ade4, 0);
                g_45aca4 = l;
                break;
            }
        }
        if (n & 16) {
        }
        if (g & 1) {
            if (!e || sub_41bf07(300, e) == 1) {
                if (l == 24) {
                    l = 0;
                } else if (l <= 5) {
                    l += 18;
                } else {
                    l -= 6;
                }
                sub_405b8d(g_45ade0, 0);
                if (!e) {
                    sub_41bef1((int)&e);
                }
            }
        } else {
            e = 0;
        }
        if (g & 4) {
            if (!h || sub_41bf07(300, h) == 1) {
                if (l == 24) {
                    l = 0;
                } else if (l >= 18) {
                    l -= 18;
                } else {
                    l += 6;
                }
                sub_405b8d(g_45ade0, 0);
                if (!h) {
                    sub_41bef1((int)&h);
                }
            }
        } else {
            h = 0;
        }
        if (g & 8) {
            if (!f || sub_41bf07(300, f) == 1) {
                if (l == 24) {
                    l = 0;
                } else if (!l || (l == 6 || (l == 12 || l == 18))) {
                    l += 5;
                } else {
                    l--;
                }
                sub_405b8d(g_45ade0, 0);
                if (!f) {
                    sub_41bef1((int)&f);
                }
            }
        } else {
            f = 0;
        }
        if (g & 2) {
            if (!c || sub_41bf07(300, c) == 1) {
                if (l == 24) {
                    l = 0;
                } else if (l == 5 || (l == 11 || (l == 17 || l == 23))) {
                    l -= 5;
                } else {
                    l++;
                }
                sub_405b8d(g_45ade0, 0);
                if (!c) {
                    sub_41bef1((int)&c);
                }
            }
        } else {
            c = 0;
        }
        if (k != l) {
            p = 1;
        }
        if (g_45a76c == 1) {
            p = 1;
            g_45a76c = 0;
            sub_42253a();
        }
        p |= sub_42a6a3();
        if (p == 1) {
            p = 0;
            g_45aca4 = l;
            k = l;
            sub_40dff0();
        }
    }
    g_45ab68 = 0;
}
