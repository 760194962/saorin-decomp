
// SYMBOL 0x41342A sub_41342a
// SYMBOL 0x41797E sub_41797e
// SYMBOL 0x43C890 g_43c890
// SYMBOL 0x43C8A8 g_43c8a8
// SYMBOL 0x43C8C0 g_43c8c0
// SYMBOL 0x43C8E8 g_43c8e8
// SYMBOL 0x43C910 g_43c910
// SYMBOL 0x43C940 g_43c940
// SYMBOL 0x43C970 g_43c970
// SYMBOL 0x43C998 g_43c998
// SYMBOL 0x43C9C0 g_43c9c0
// SYMBOL 0x43C9CC g_43c9cc
// SYMBOL 0x4563C0 g_4563c0
// SYMBOL 0x4563CC g_4563cc
// SYMBOL 0x4563D0 g_4563d0
// SYMBOL 0x4563DC g_4563dc
// SYMBOL 0x4563E8 g_4563e8
// SYMBOL 0x4563F4 g_4563f4
// SYMBOL 0x4563F8 g_4563f8
// SYMBOL 0x456404 g_456404
// SYMBOL 0x456408 g_456408
// SYMBOL 0x456414 g_456414
// SYMBOL 0x45AB14 g_45ab14
// SYMBOL 0x45AB1C g_45ab1c

int sub_41342a();
int sub_41797e();
extern int g_43c890[];
extern int g_43c8a8[];
extern int g_43c8c0[];
extern int g_43c8e8[];
extern int g_43c910[];
extern int g_43c940[];
extern int g_43c970[];
extern int g_43c998[];
extern int g_43c9c0[];
extern int g_43c9cc;
extern int g_4563c0[];
extern int g_4563cc;
extern int g_4563d0[];
extern int g_4563dc;
extern int g_4563e8[];
extern int g_4563f4;
extern int g_4563f8[];
extern int g_456404;
extern int g_456408[];
extern int g_456414;
extern int g_45ab14;
extern int g_45ab1c;

// FUNCTION 0x408DD7
int sub_408dd7(void)
{
    int p;
    int a;
    int b;
    int c;

    for (b = 0; b < 4; b++) {
        if (!g_43c9c0[b] && (b != 3 && (b != 2 || !g_43c9cc))) {
            g_456408[b] = 350;
            g_4563d0[b] = (unsigned)sub_41797e(2) % 200 + 30;
            g_4563e8[b] = 0;
            g_4563c0[b] = 10000;
            if ((unsigned)((unsigned)sub_41797e(2) % 100) < 50) {
                g_4563f8[b] = -60;
                g_43c9c0[b] = 1;
            } else {
                g_4563f8[b] = 700;
                g_43c9c0[b] = 2;
            }
            if (b == 2) {
                g_43c9cc = g_43c9c0[b];
                g_4563dc = g_4563d0[b] + 80;
                g_4563f4 = g_4563e8[b];
                g_4563cc = g_4563c0[b];
                g_456404 = g_4563f8[b];
                g_456414 = g_456408[b];
            }
        }
        g_4563d0[b]--;
        if (g_4563d0[b] <= 0 && g_43c9c0[b]) {
            if (g_43c9c0[b] == 1) {
                switch (b) {
                case 0:
                    g_4563f8[b] += 8;
                    g_4563c0[b] = g_43c890[g_4563e8[b]];
                    g_4563e8[b]++;
                    if (g_4563e8[b] == 6) {
                        g_4563e8[b] = 0;
                    }
                    break;
                case 1:
                    g_4563f8[b] += 2;
                    g_4563c0[b] = g_43c8c0[g_4563e8[b]];
                    g_4563e8[b]++;
                    if (g_4563e8[b] == 10) {
                        g_4563e8[b] = 0;
                    }
                    break;
                case 2:
                    g_4563f8[b] += 3;
                    g_4563c0[b] = g_43c910[g_4563e8[b]];
                    g_4563e8[b]++;
                    if (g_4563e8[b] == 12) {
                        g_4563e8[b] = 0;
                    }
                    break;
                case 3:
                    g_4563f8[b] += 4;
                    g_4563c0[b] = g_43c970[g_4563e8[b]];
                    g_4563e8[b]++;
                    if (g_4563e8[b] == 6) {
                        g_4563e8[b] = 0;
                    }
                    break;
                }
            } else {
                switch (b) {
                case 0:
                    g_4563f8[b] -= 8;
                    g_4563c0[b] = g_43c8a8[g_4563e8[b]];
                    g_4563e8[b]++;
                    if (g_4563e8[b] == 6) {
                        g_4563e8[b] = 0;
                    }
                    break;
                case 1:
                    g_4563f8[b] -= 2;
                    g_4563c0[b] = g_43c8e8[g_4563e8[b]];
                    g_4563e8[b]++;
                    if (g_4563e8[b] == 10) {
                        g_4563e8[b] = 0;
                    }
                    break;
                case 2:
                    g_4563f8[b] -= 3;
                    g_4563c0[b] = g_43c940[g_4563e8[b]];
                    g_4563e8[b]++;
                    if (g_4563e8[b] == 12) {
                        g_4563e8[b] = 0;
                    }
                    break;
                case 3:
                    g_4563f8[b] -= 4;
                    g_4563c0[b] = g_43c998[g_4563e8[b]];
                    g_4563e8[b]++;
                    if (g_4563e8[b] == 10) {
                        g_4563e8[b] = 0;
                    }
                    break;
                }
            }
        }
    }
    p = g_45ab14;
    for (b = 3; b >= 0; b--) {
        if (g_43c9c0[b] && (unsigned)g_4563c0[b] < *(int *)p) {
            a = *(int *)(p + g_4563c0[b] * 4 + 4);
            c = g_45ab14 + (unsigned)a / 2 * 2;
            sub_41342a(g_4563f8[b], g_456408[b], c, 0, 0, g_45ab1c, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
        }
    }
    for (b = 0; b < 4; b++) {
        if (g_4563f8[b] >= 730 || g_4563f8[b] <= -100) {
            g_43c9c0[b] = 0;
        }
    }
}
