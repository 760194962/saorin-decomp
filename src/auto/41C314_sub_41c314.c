#include <windows.h>

// SYMBOL 0x4070F9 sub_4070f9
// SYMBOL 0x409820 sub_409820
// SYMBOL 0x4098CC sub_4098cc
// SYMBOL 0x40A770 sub_40a770
// SYMBOL 0x40EE10 sub_40ee10
// SYMBOL 0x41B648 sub_41b648
// SYMBOL 0x41B823 sub_41b823
// SYMBOL 0x41D836 sub_41d836
// SYMBOL 0x41D90D sub_41d90d
// SYMBOL 0x41F7D0 str_printf
// SYMBOL 0x420B31 sub_420b31
// SYMBOL 0x420C96 sub_420c96
// SYMBOL 0x423BD0 sub_423bd0
// SYMBOL 0x424C2C sub_424c2c
// SYMBOL 0x43EAB0 g_43eab0
// SYMBOL 0x43EAB4 g_43eab4
// SYMBOL 0x45A20C g_45a20c
// SYMBOL 0x45A250 g_45a250
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45ABBC g_45abbc
// SYMBOL 0x45ABC0 g_45abc0

int sub_4070f9();
int sub_409820();
int sub_4098cc();
int sub_40a770();
int sub_40ee10();
int sub_41b648();
int sub_41b823();
int sub_41d836();
int sub_41d90d();
int str_printf();
int sub_420b31();
int sub_420c96();
int sub_423bd0();
int sub_424c2c();
extern int g_43eab0[];
extern int g_43eab4[];
extern int g_45a20c;
extern int g_45a250;
extern int g_45ab74;
extern int g_45abbc;
extern int g_45abc0;

// FUNCTION 0x41C314
int sub_41c314(void)
{
    int p;
    int a[13];
    int c;
    int b;
    int d;
    int e;
    int f;

    g_45ab74 = 11;
    g_45abbc = 0;
    g_45a20c = 1;
    g_45abc0 = 1;
    g_45a250 = 1;
    sub_420b31();
    f = 2;
    d = 0;
    e = 10000;
    while (1) {
        if (g_45ab74 == 9) {
            break;
        }
        if (e != d) {
            e = d;
            str_printf((int)a, "dou%03d.grp", d * 2);
            sub_41d836("saorin02.pak", (int)a, 0);
        }
        f = sub_40ee10(f);
        sub_40a770();
        switch (f) {
        case 0:
            d--;
            if (d <= 0) {
                d = 0;
                g_45a250 = 1;
            } else {
                g_45a250 = 0;
            }
            break;
        case 1:
            d++;
            if (d >= 12) {
                d = 12;
                g_45a250 = 2;
            } else {
                g_45a250 = 0;
            }
            break;
        case 2:
            g_45abc0 = 0;
            p = g_43eab0[d * 2];
            b = g_43eab4[d * 2] + p;
            for (c = p; b > c; c++) {
                sub_420c96(c);
            }
            g_45abc0 = 1;
            sub_4098cc(5);
            sub_423bd0();
            sub_424c2c();
            sub_41b823();
            d = sub_41d90d(d, "saorin02.pak", "dou%03d.grp", 13, 0, 1);
            e = d;
            if (!d) {
                g_45a250 = 1;
            } else if (d == 12) {
                g_45a250 = 2;
            } else {
                g_45a250 = 0;
            }
            sub_41b648();
            str_printf((int)a, "dou%03d.grp", d * 2);
            sub_41d836("saorin02.pak", (int)a, 0);
            sub_4098cc(0);
            sub_40a770();
            sub_409820(5);
            break;
        }
        if (f == 3) {
            break;
        }
    }
    sub_4070f9(0);
    g_45abc0 = 0;
    g_45a20c = 0;
    g_45abbc = 1;
    g_45ab74 = 10;
}
