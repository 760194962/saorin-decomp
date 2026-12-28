#include <windows.h>

// SYMBOL 0x406BD9 sub_406bd9
// SYMBOL 0x41BEF1 sub_41bef1
// SYMBOL 0x427F7C sub_427f7c
// SYMBOL 0x427FD7 sub_427fd7
// SYMBOL 0x427FFE sub_427ffe
// SYMBOL 0x428025 sub_428025
// SYMBOL 0x42821A sub_42821a
// SYMBOL 0x456698 g_456698
// SYMBOL 0x45669C g_45669c
// SYMBOL 0x458DC4 g_458dc4
// SYMBOL 0x45A2AC g_45a2ac
// SYMBOL 0x45A6E8 g_45a6e8
// SYMBOL 0x45A718 g_45a718
// SYMBOL 0x45AB6C g_45ab6c
// SYMBOL 0x45ABA4 g_45aba4
// SYMBOL 0x45ABB0 g_45abb0
// SYMBOL 0x45ABB4 g_45abb4
// SYMBOL 0x45ADD0 g_45add0
// SYMBOL 0x45B294 g_45b294

int sub_406bd9();
int sub_41bef1();
int sub_427f7c();
int sub_427fd7();
int sub_427ffe();
int sub_428025();
int sub_42821a(int, int, int, int, char, char, int);
extern int g_456698;
extern int g_45669c;
extern int g_458dc4;
extern int g_45a2ac;
extern int g_45a6e8;
extern char g_45a718;
extern int g_45ab6c;
extern int g_45aba4;
extern char g_45abb0;
extern int g_45abb4;
extern int g_45add0;
extern int g_45b294;

// FUNCTION 0x42795C
int sub_42795c(int a1, int a2, int a3, int a4, int a5)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;

    d = 0;
    a1 += a4;
    c = 0;
    p = 0;
    while (1) {
        f = *(unsigned char *)a1;
        if (!f) {
            break;
        }
        a1++;
        d++;
        e = 1;
        switch (f) {
        case 114:
            p = 0;
            b = sub_428025(a1, (int)&a);
            if (!b) {
                g_45669c += g_45aba4;
            } else {
                a1 += b;
                d += b;
                g_45669c += a;
            }
            g_456698 = g_458dc4;
            e = 0;
            break;
        case 99:
            p = 0;
            b = sub_428025(a1, (int)&a);
            if (!b) {
            } else {
                a1 += b;
                d += b;
            }
            sub_427fd7(a);
            e = 0;
            break;
        case 98:
            p = 0;
            b = sub_428025(a1, (int)&a);
            if (!b) {
            } else {
                a1 += b;
                d += b;
            }
            sub_427ffe(a);
            e = 0;
            break;
        case 102:
            p = 0;
            b = sub_428025(a1, (int)&a);
            if (!b) {
                sub_406bd9(24);
            } else {
                a1 += b;
                d += b;
                sub_406bd9(a);
            }
            e = 0;
            break;
        case 119:
            g_45a6e8 += g_45add0;
            p = 1;
            b = sub_428025(a1, (int)&a);
            if (!b) {
                g_45add0 = 0;
            } else {
                a1 += b;
                d += b;
                g_45add0 = a;
            }
            e = 0;
            break;
        case 116:
            g_45a6e8 += g_45add0;
            p = 0;
            b = sub_428025(a1, (int)&a);
            if (!b) {
                g_45add0 = 0;
            } else {
                a1 += b;
                d += b;
                g_45add0 = a;
            }
            e = 0;
            g_45a6e8 -= g_45add0;
            break;
        case 115:
            p = 0;
            c = 1;
            e = 0;
            break;
        case 101:
            p = 0;
            c = 0;
            e = 0;
            break;
        case 110:
            p = 0;
            g_45ab6c = 1;
            e = 0;
            break;
        case 103:
            p = 0;
            sub_41bef1((int)&g_45a6e8);
            e = 0;
            break;
        case 123:
            sub_41bef1((int)&g_45a6e8);
            p = 0;
            sub_427f7c();
            g_456698 = a2;
            g_45669c = a3;
            g_458dc4 = a2;
            e = 0;
            break;
        case 107:
            p = 1;
            g_45abb4 = 1;
            g_45a2ac = 0;
            e = 0;
            break;
        case 125:
            p = 1;
            g_45b294 = 1;
            e = 0;
            break;
        }
        if (e == 1) {
            p = 1;
            if ((unsigned)f < 128 || ((unsigned)f >= 160 && (unsigned)f <= 223 || (unsigned)f >= 254)) {
                sub_42821a(f, g_456698, g_45669c, g_45aba4, g_45abb0, g_45a718, a5);
                g_456698 += g_45aba4;
            } else {
                f <<= 8;
                f |= *(unsigned char *)a1;
                a1++;
                d++;
                sub_42821a(f, g_456698, g_45669c, g_45aba4, g_45abb0, g_45a718, a5);
                g_456698 += g_45aba4;
            }
        }
        if (!c && (p == 1 && (!g_45a2ac || (g_45ab6c == 1 || g_45abb4 == 1)))) {
            break;
        }
    }
    if (g_45b294 == 1 || g_45abb4 == 1) {
        g_45a6e8 = 0;
    } else if (e == 1) {
        g_45a6e8 += g_45add0;
    }
    return d;
}
