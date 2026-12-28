#include <windows.h>

// SYMBOL 0x43C4C0 g_43c4c0
// SYMBOL 0x454A80 g_454a80

extern int g_43c4c0[];
extern char g_454a80[];

// FUNCTION 0x4051F0
int sub_4051f0(int a1, int a2)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int g;
    int h;
    int i;
    int j;
    int k;
    int l;

    e = a1;
    l = *(int *)e;
    e += 4;
    k = *(int *)e;
    e += 4;
    l -= 8;
    a = 8;
    j = GlobalAlloc(8258, k);
    p = GlobalLock(j);
    i = 0;
    b = 0;
    while (1) {
        if (a == 8) {
            a = 0;
            h = *(unsigned char *)e;
            e++;
            l--;
        }
        if (h & g_43c4c0[a]) {
            *(char *)p = *(char *)e;
            p++;
            g_454a80[b] = *(char *)e;
            e++;
            l--;
            b = b + 1 & 4095;
            if (i < 4096) {
                i++;
            }
        } else {
            d = *(unsigned short *)e;
            e += 2;
            l -= 2;
            c = d & 15;
            d >>= 4;
            if (c < 15) {
                c += 3;
            } else {
                c = *(unsigned char *)e;
                e++;
                l--;
                c += 18;
            }
            f = p;
            for (g = 0; g < c; g++) {
                *(char *)p = g_454a80[d];
                d++;
                p++;
                if (d >= i) {
                    d = 0;
                }
            }
            for (g = 0; g < c; g++) {
                g_454a80[b] = *(char *)f;
                f++;
                b = b + 1 & 4095;
                if (i < 4096) {
                    i++;
                }
            }
        }
        a++;
        if (!l) {
            break;
        }
    }
    GlobalUnlock(j);
    *(int *)a2 = j;
    return k;
}
