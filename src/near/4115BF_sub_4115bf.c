
// SYMBOL 0x41342A sub_41342a
// SYMBOL 0x4174C0 sub_4174c0
// SYMBOL 0x43CFE0 g_43cfe0
// SYMBOL 0x43CFF0 g_43cff0
// SYMBOL 0x45A230 g_45a230
// SYMBOL 0x45A700 g_45a700
// SYMBOL 0x45A724 g_45a724
// SYMBOL 0x45AB00 g_45ab00
// SYMBOL 0x45AB14 g_45ab14
// SYMBOL 0x45AB1C g_45ab1c

int sub_41342a();
int sub_4174c0();
extern int pad0;     // moves the symbols that follow in the compiler's memory
extern int g_43cfe0[];
extern int g_43cff0[];
extern int g_45a230[];
extern int g_45a700[];
extern int g_45a724;
extern int g_45ab00[];
extern int g_45ab14;
extern int g_45ab1c;

// FUNCTION 0x4115BF
int sub_4115bf(void)
{
    int a;
    int b;
    int c;
    int p;
    int d;
    int e;
    int f;

    if (!g_45a724) {
        return;
    }
    if (g_45a724 == 1) {
        e = 0;
        p = 3;
    } else {
        e = 3;
        p = 4;
    }
    a = g_45ab14;
    for (c = 0; p > c; c++) {
        if (g_45a230[c]) {
            for (d = 0; g_45a230[c] > d; d++) {
                sub_4174c0(g_43cfe0[c] + 32, g_43cff0[c] + 80 - d, g_43cfe0[c] + 64, g_43cff0[c] + 80 - d, 19);
            }
        }
        if ((unsigned)(e + c) < *(int *)a) {
            b = *(int *)(a + (e + c) * 4 + 4);
            f = g_45ab14 + (unsigned)b / 2 * 2;
            sub_41342a(g_43cfe0[c], g_43cff0[c], f, 0, 0, g_45ab1c, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
        }
        if (g_45a700[c] == 1 && (unsigned)(g_45a700[c] + 7) < *(int *)a) {
            b = *(int *)(a + g_45ab00[c] * 4 + 32);
            f = g_45ab14 + (unsigned)b / 2 * 2;
            sub_41342a(g_43cfe0[c], g_43cff0[c] - 10, f, 0, 0, g_45ab1c, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
        }
    }
}
