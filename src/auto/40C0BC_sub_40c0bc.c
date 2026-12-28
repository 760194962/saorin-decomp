#include <windows.h>

// SYMBOL 0x405B8D sub_405b8d
// SYMBOL 0x405FD6 sub_405fd6
// SYMBOL 0x409F95 sub_409f95
// SYMBOL 0x40A770 sub_40a770
// SYMBOL 0x40FB42 sub_40fb42
// SYMBOL 0x4123DA sub_4123da
// SYMBOL 0x41BADE sub_41bade
// SYMBOL 0x420C96 sub_420c96
// SYMBOL 0x423610 sub_423610
// SYMBOL 0x426448 sub_426448
// SYMBOL 0x43CAD8 g_43cad8
// SYMBOL 0x43CADC g_43cadc
// SYMBOL 0x43CAE0 g_43cae0
// SYMBOL 0x45A230 g_45a230
// SYMBOL 0x45A234 g_45a234
// SYMBOL 0x45A238 g_45a238
// SYMBOL 0x45A23C g_45a23c
// SYMBOL 0x45A700 g_45a700
// SYMBOL 0x45A704 g_45a704
// SYMBOL 0x45A708 g_45a708
// SYMBOL 0x45A70C g_45a70c
// SYMBOL 0x45A724 g_45a724
// SYMBOL 0x45AB00 g_45ab00
// SYMBOL 0x45AB04 g_45ab04
// SYMBOL 0x45AB08 g_45ab08
// SYMBOL 0x45AB0C g_45ab0c
// SYMBOL 0x45AB10 g_45ab10
// SYMBOL 0x45AB14 g_45ab14
// SYMBOL 0x45AB18 g_45ab18
// SYMBOL 0x45AB1C g_45ab1c
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45ABBC g_45abbc

int sub_405b8d();
int sub_405fd6();
int sub_409f95();
int sub_40a770();
int sub_40fb42();
int sub_4123da();
int sub_41bade();
int sub_420c96();
int sub_423610();
int sub_426448();
extern int pad0;     // moves the symbols that follow in the compiler's memory
extern int g_45a230[];
extern int g_43cad8[];
extern int g_45a234;
extern int g_43cadc;
extern int g_45a238;
extern int g_43cae0;
extern int g_45a23c;
extern int g_45a700;
extern int g_45a704;
extern int g_45a708;
extern int g_45a70c;
extern int g_45a724;
extern int g_45ab00;
extern int g_45ab04;
extern int g_45ab08;
extern int g_45ab0c;
extern int g_45ab10;
extern int g_45ab14;
extern int g_45ab18;
extern int g_45ab1c;
extern int g_45ab74;
extern int g_45abbc;

// FUNCTION 0x40C0BC
int sub_40c0bc(void)
{
    int p;
    int a;
    int b;
    int c;
    int d[1];
    int e;
    int f;
    int g;
    unsigned char h;

    g_45ab74 = 11;
    p = 0;
    a = 0;
    d[0] = sub_41bade(0, 0);
    c = sub_41bade(1, 1);
    b = sub_41bade(4, 1);
    if (sub_423610("saorin01.pak", "saochara.spr", 1, (int)&g_45ab10)) {
        g_45ab14 = GlobalLock(g_45ab10);
    }
    if (sub_423610("saorin01.pak", "saochara.cip", 1, (int)&g_45ab10 + 8)) {
        g_45ab1c = GlobalLock(g_45ab18);
    }
    sub_40fb42("saorin01.pak", "saochara.c16");
    sub_409f95();
    g_45abbc = 0;
    g_45a724 = 1;
    g_45a230[0] = 0;
    g_45a234 = 0;
    g_45a238 = 0;
    g_45a23c = 0;
    g_45ab00 = 1;
    g_45ab04 = 0;
    g_45ab08 = 2;
    g_45ab0c = 0;
    g_45a700 = 0;
    g_45a704 = 0;
    g_45a708 = 0;
    g_45a70c = 0;
    sub_420c96(0);
    sub_420c96(1);
    sub_420c96(2);
    sub_420c96(3);
    sub_420c96(4);
    sub_420c96(5);
    sub_405b8d(d[0], 0);
    while (1) {
        sub_426448((int)&g, (int)&f, (int)&h);
        if (h & 16) {
            g_45ab74 = 9;
        }
        if (g_45ab74 == 9) {
            break;
        }
        for (e = 0; e < 4; e++) {
            g_45a230[e] += 2;
            if (g_43cad8[e] <= g_45a230[e]) {
                g_45a230[e] = g_43cad8[e];
            }
        }
        for (e = 0; e < 4; e++) {
            if (g_43cad8[e] != g_45a230[e]) {
                break;
            }
        }
        if (e == 4) {
            a = 1;
        }
        sub_40a770();
        if (g_43cad8[0] == g_45a230[0] && p == 1 || (g_43cadc == g_45a234 && p == 2 || g_43cae0 == g_45a238 && !p)) {
            sub_405b8d(c, 0);
            if (!p) {
                sub_420c96(6);
                g_45a708 = 1;
                sub_420c96(7);
                sub_420c96(8);
                sub_420c96(9);
                sub_420c96(10);
            }
            if (p == 1) {
                sub_420c96(11);
                g_45a700 = 1;
                sub_420c96(12);
                sub_420c96(13);
                sub_420c96(14);
                sub_420c96(15);
                sub_420c96(16);
            }
            if (p == 2) {
                sub_420c96(17);
                sub_405b8d(b, 0);
                g_45a704 = 1;
                sub_420c96(18);
                sub_420c96(19);
                sub_420c96(20);
                sub_420c96(21);
                sub_420c96(22);
                sub_420c96(23);
                sub_420c96(24);
                sub_420c96(25);
                sub_420c96(26);
            }
            p++;
            if (p < 3) {
                sub_405b8d(d[0], 0);
            }
        }
        if (a == 1) {
            break;
        }
    }
    g_45a724 = 0;
    g_45abbc = 1;
    sub_4123da((int)&g_45ab10);
    for (e = 0; e < 3; e++) {
        sub_405fd6(d[e]);
    }
    g_45ab74 = 10;
}
