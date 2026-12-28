#include <windows.h>

// SYMBOL 0x4051F0 sub_4051f0
// SYMBOL 0x42012D sub_42012d

int sub_4051f0();
int sub_42012d();
extern int pad0, pad1, pad2;     // moves the symbols that follow in the compiler's memory

// FUNCTION 0x423610
int sub_423610(int a1, int a2, int a3, int a4)
{
    int P;
    int q;
    int a;
    int r;
    int b;
    int s;
    int c;
    int t;
    int d[34];
    int u;
    int e;
    int v;
    int f;
    int g;
    int h;
    int i;
    int j;
    int l;
    int m;
    int k;
    int p;
    int n;
    int o;

    P = 0;
    j = 0;
    n = OpenFile(a1, (int)d, 0);
    if (n != -1) {
        _lread(n, (int)&q, 4);
        s = q * 28;
        v = GlobalAlloc(8258, s);
        m = GlobalLock(v);
        _lread(n, m, s);
        h = 0;
        k = (unsigned)q >> 1;
        l = q;
        while (1) {
            r = a2;
            f = sub_42012d(r);
            e = k * 28 + m;
            g = sub_42012d(e);
            u = 0;
            if (g == f) {
                u = 1;
            } else if (g > f) {
                f = g;
            }
            for (t = 0; f > t; t++) {
                if (*(char *)e > *(char *)r) {
                    p = k;
                    l = k;
                    k = (unsigned)(l + h) >> 1;
                    u = 0;
                    break;
                }
                if (*(char *)e < *(char *)r) {
                    p = k;
                    h = k;
                    k = (unsigned)(l + h) >> 1;
                    u = 0;
                    break;
                }
                r++;
                e++;
            }
            if (u == 1) {
                j = *(int *)(m + k * 28 + 16);
                b = *(int *)(m + k * 28 + 24);
                a = *(int *)(m + k * 28 + 20);
                if (b && j) {
                    switch (a) {
                    case 0:
                        _llseek(n, b, 0);
                        P = GlobalAlloc(8258, j);
                        c = GlobalLock(P);
                        _lread(n, c, j);
                        GlobalUnlock(P);
                        break;
                    case 1:
                        _llseek(n, b, 0);
                        if (a3 == 1) {
                            i = GlobalAlloc(8258, j);
                            o = GlobalLock(i);
                            _lread(n, o, j);
                            j = sub_4051f0(o, (int)&P);
                            GlobalUnlock(i);
                            GlobalFree(i);
                        } else {
                            P = GlobalAlloc(8258, j);
                            c = GlobalLock(P);
                            _lread(n, c, j);
                            GlobalUnlock(P);
                        }
                        break;
                    }
                    break;
                } else {
                    break;
                }
            }
            if (p == k || (unsigned)k >= q) {
                break;
            }
        }
        _lclose(n);
        GlobalUnlock(v);
        GlobalFree(v);
        goto L_423a86;
    }
L_423a86: ;
    *(int *)a4 = P;
    return j;
}
