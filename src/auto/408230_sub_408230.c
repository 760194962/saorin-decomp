#include <windows.h>

// SYMBOL 0x408741 sub_408741
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4

int sub_408741();
extern int pad0, pad1;     // moves the symbols that follow in the compiler's memory
extern int g_45aba8;
extern int g_45abc4;

// FUNCTION 0x408230
int sub_408230(int a1, int a2, int a3, int a4)
{
    int P;
    int p;
    int q;
    int a;
    int r;
    int s;
    int c;
    int t;
    int d;
    int u;
    int e;
    int v;
    int f;
    int w;
    int g;
    int b;
    int x;
    int h;
    int y;
    int i;
    int j[1];
    int k;
    int l;
    int m;
    int n;
    int o[1];

    a = 0;
    s = 0;
    p = g_45aba8 - 1;
    c = g_45abc4 - 1;
    u = a + 0x80000000;
    r = s + 0x80000000;
    g = p + 0x80000000;
    t = c + 0x80000000;
    for (f = 0; f < 4; f++) {
        j[f] = 0;
        o[f] = 0;
    }
    if (*(int *)a1 < a) {
        i = 1;
    } else if (*(int *)a1 > p) {
        x = 1;
    }
    if (*(int *)a2 < s) {
        j[0] = 1;
    } else if (*(int *)a2 > c) {
        y = 1;
    }
    if (*(int *)a3 < a) {
        m = 1;
    } else if (*(int *)a3 > p) {
        l = 1;
    }
    if (*(int *)a4 < s) {
        o[0] = 1;
    } else if (*(int *)a4 > c) {
        n = 1;
    }
    for (f = 0; f < 4; f++) {
        if (j[f] == 1 && o[f] == 1) {
            return 1;
        }
    }
    P = *(int *)a1 + 0x80000000;
    v = P;
    d = *(int *)a2 + 0x80000000;
    h = d;
    q = *(int *)a3 + 0x80000000;
    w = q;
    e = *(int *)a4 + 0x80000000;
    k = e;
    for (f = 0; f < 4; f++) {
        if (j[f] == 1) {
            if (i == 1) {
                b = sub_408741(v, h, w, k, u);
                if ((unsigned)b >= r && (unsigned)b <= t) {
                    P = u;
                    d = b;
                    break;
                }
            }
            if (x == 1) {
                b = sub_408741(w, k, v, h, g);
                if ((unsigned)b >= r && (unsigned)b <= t) {
                    P = g;
                    d = b;
                    break;
                }
            }
            if (j[0] == 1) {
                b = sub_408741(h, v, k, w, r);
                if ((unsigned)b >= u && (unsigned)b <= g) {
                    P = b;
                    d = r;
                    break;
                }
            }
            if (y == 1) {
                b = sub_408741(k, w, h, v, t);
                if ((unsigned)b >= u && (unsigned)b <= g) {
                    P = b;
                    d = t;
                    break;
                }
            }
            return 1;
        }
    }
    for (f = 0; f < 4; f++) {
        if (o[f] == 1) {
            if (m == 1) {
                b = sub_408741(w, k, v, h, u);
                if ((unsigned)b >= r && (unsigned)b <= t) {
                    q = u;
                    e = b;
                    break;
                }
            }
            if (l == 1) {
                b = sub_408741(v, h, w, k, g);
                if ((unsigned)b >= r && (unsigned)b <= t) {
                    q = g;
                    e = b;
                    break;
                }
            }
            if (o[0] == 1) {
                b = sub_408741(k, w, h, v, r);
                if ((unsigned)b >= u && (unsigned)b <= g) {
                    q = b;
                    e = r;
                    break;
                }
            }
            if (n == 1) {
                b = sub_408741(h, v, k, w, t);
                if ((unsigned)b >= u && (unsigned)b <= g) {
                    q = b;
                    e = t;
                    break;
                }
            }
            return 1;
        }
    }
    *(int *)a1 = P + 0x80000000;
    *(int *)a2 = d + 0x80000000;
    *(int *)a3 = q + 0x80000000;
    *(int *)a4 = e + 0x80000000;
    return 0;
}
