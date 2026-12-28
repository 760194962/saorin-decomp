#include <windows.h>

// SYMBOL 0x4538F8 g_4538f8
// SYMBOL 0x4566A0 g_4566a0
// SYMBOL 0x457A28 g_457a28
// SYMBOL 0x458DB0 g_458db0
// SYMBOL 0x458DB4 g_458db4
// SYMBOL 0x45A710 g_text_dc

extern int g_4538f8;
extern int g_4566a0;
extern int g_457a28;
extern int g_458db0;
extern int g_458db4;
extern int g_text_dc;

// FUNCTION 0x4283C7
int sub_4283c7(int a1)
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

    if (GetGlyphOutlineA(g_text_dc, a1, 0, (int)&g_458db0, 0, 0, (int)&g_4538f8) == -1) {
        return 0;
    }
    p = GetGlyphOutlineA(g_text_dc, a1, 1, (int)&g_458db0, 0, 0, (int)&g_4538f8);
    e = (int)&g_4566a0;
    GetGlyphOutlineA(g_text_dc, a1, 1, (int)&g_458db0, p, e, (int)&g_4538f8);
    c = (unsigned)(g_458db0 + 7) >> 3;
    l = ((unsigned)(g_458db0 + 31 & -32) >> 3) - c;
    k = g_458db0 & 7;
    a = g_458db0;
    d = g_458db4;
    f = (int)&g_457a28;
    j = (int)&g_457a28;
    *(short *)j = a;
    *(short *)(j + 2) = d;
    f += 4;
    for (g = 0; d > g; g++) {
        for (h = 0; c > h; h++) {
            b = *(char *)e;
            e++;
            if (c - 1 != h || !k) {
                for (i = 0; i < 8; i++) {
                    if (b & 128) {
                        *(char *)f = 1;
                        f++;
                    } else {
                        *(char *)f = 0;
                        f++;
                    }
                    b <<= 1;
                }
            } else {
                for (i = 0; k > i; i++) {
                    if (b & 128) {
                        *(char *)f = 1;
                        f++;
                    } else {
                        *(char *)f = 0;
                        f++;
                    }
                    b <<= 1;
                }
            }
        }
        for (h = 0; l > h; h++) {
            e++;
        }
    }
    return (int)&g_457a28;
}
