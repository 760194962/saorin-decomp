
// SYMBOL 0x405B8D sub_405b8d
// SYMBOL 0x40A770 sub_40a770
// SYMBOL 0x41BEF1 sub_41bef1
// SYMBOL 0x41BF07 sub_41bf07
// SYMBOL 0x426448 sub_426448
// SYMBOL 0x4265B4 sub_4265b4
// SYMBOL 0x429BE3 sub_429be3
// SYMBOL 0x43D508 g_43d508
// SYMBOL 0x43D528 g_43d528
// SYMBOL 0x43D548 g_43d548
// SYMBOL 0x43D568 g_43d568
// SYMBOL 0x45A220 g_45a220
// SYMBOL 0x45A298 g_45a298
// SYMBOL 0x45A6F0 g_45a6f0
// SYMBOL 0x45A75C g_45a75c
// SYMBOL 0x45A760 g_45a760
// SYMBOL 0x45A88C g_45a88c
// SYMBOL 0x45A890 g_45a890
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45AB94 g_45ab94
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4
// SYMBOL 0x45AC50 g_45ac50
// SYMBOL 0x45AC54 g_45ac54
// SYMBOL 0x45AC58 g_45ac58
// SYMBOL 0x45B274 g_45b274

int sub_405b8d();
int sub_40a770();
int sub_41bef1();
int sub_41bf07();
int sub_426448();
int sub_4265b4();
int sub_429be3();
extern int g_43d508[];
extern int g_43d528[];
extern int g_43d548[];
extern int g_43d568[];
extern int g_45a220;
extern int g_45a298;
extern int g_45a6f0;
extern int g_45a75c;
extern int g_45a760;
extern int g_45a88c;
extern int g_45a890;
extern int g_45ab74;
extern int g_45ab94;
extern int g_45aba8;
extern int g_45abc4;
extern int g_45ac50;
extern int g_45ac54;
extern int g_45ac58;
extern int g_45b274;

// FUNCTION 0x4180F0
int sub_4180f0(int a1)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    unsigned char f;
    int h;
    unsigned char i;
    int k;
    int j;
    int l;
    int g;
    unsigned char m;

    sub_4265b4(0);
    g_45a220 = a1;
    j = g_45a220;
    k = j;
    g_45a298 = 0;
    g_45ab94 = 0;
    b = 0;
    e = b;
    h = e;
    d = h;
    l = g_45aba8 * g_45a890 / g_45a75c;
    p = g_45abc4 * g_45a88c / g_45a760;
    g = 0;
    a = 0;
    while (1) {
        if (g_45ab74 == 9) {
            break;
        }
        sub_429be3();
        sub_426448((int)&i, (int)&f, (int)&m);
        l = g_45aba8 * g_45a890 / g_45a75c;
        p = g_45abc4 * g_45a88c / g_45a760;
        if (g != l || a != p) {
            g = l;
            a = p;
            for (c = 0; c < 8; c++) {
                if (g_43d508[c] <= l && (g_43d548[c] >= l && (g_43d528[c] <= p && g_43d568[c] >= p))) {
                    k = c;
                    break;
                }
            }
            if (c == 8) {
                k = 10000;
            }
        }
        if (f & 32 && (!g_45a298 && k < g_45a6f0)) {
            g_45a298 = 1;
        }
        if (!(i & 32) && g_45a298 == 1) {
            g_45a298 = 0;
            if (k < g_45a6f0) {
                sub_405b8d(g_45ac54, 0);
                break;
            }
        }
        if (m & 16 && !g_45b274) {
            g_45ab94 = 1;
        }
        if (!(i & 16) && g_45ab94 == 1) {
            g_45ab94 = 0;
            sub_405b8d(g_45ac58, 0);
            k = g_45a6f0 - 1;
            break;
        }
        if (f & 1) {
            if (!d || sub_41bf07(500, d) == 1) {
                if (k >= g_45a6f0) {
                    k = 0;
                } else {
                    while (1) {
                        if ((k -= 2) < 0) {
                            k += (g_45a6f0 & 1) + g_45a6f0;
                        }
                        if (k >= 0 && k < g_45a6f0) {
                            break;
                        }
                    }
                }
                sub_405b8d(g_45ac50, 0);
                if (!d) {
                    sub_41bef1((int)&d);
                }
            }
        } else {
            d = 0;
        }
        if (f & 4) {
            if (!h || sub_41bf07(500, h) == 1) {
                if (k >= g_45a6f0) {
                    k = 0;
                } else {
                    while (1) {
                        k += 2;
                        if (k >= g_45a6f0) {
                            k -= (g_45a6f0 & 1) + g_45a6f0;
                        }
                        if (k >= 0 && k < g_45a6f0) {
                            break;
                        }
                    }
                }
                sub_405b8d(g_45ac50, 0);
                if (!h) {
                    sub_41bef1((int)&h);
                }
            }
        } else {
            h = 0;
        }
        if (f & 8) {
            if (!e || sub_41bf07(500, e) == 1) {
                if (k >= g_45a6f0) {
                    k = 0;
                } else {
                    if (!k || (k == 2 || (k == 4 || k == 6))) {
                        k++;
                    } else {
                        k--;
                    }
                    if (k < 0 || k >= g_45a6f0) {
                        if (!k || (k == 2 || (k == 4 || k == 6))) {
                            k++;
                        } else {
                            k--;
                        }
                    }
                }
                sub_405b8d(g_45ac50, 0);
                if (!e) {
                    sub_41bef1((int)&e);
                }
            }
        } else {
            e = 0;
        }
        if (f & 2) {
            if (!b || sub_41bf07(500, b) == 1) {
                if (k >= g_45a6f0) {
                    k = 0;
                } else {
                    if (k == 1 || (k == 3 || (k == 5 || k == 7))) {
                        k--;
                    } else {
                        k++;
                    }
                    if (k < 0 || k >= g_45a6f0) {
                        if (k == 1 || (k == 3 || (k == 5 || k == 7))) {
                            k--;
                        } else {
                            k++;
                        }
                    }
                }
                sub_405b8d(g_45ac50, 0);
                if (!b) {
                    sub_41bef1((int)&b);
                }
            }
        } else {
            b = 0;
        }
        if (j != k) {
            j = k;
            g_45a220 = k;
        }
        sub_40a770();
    }
    return k;
}
