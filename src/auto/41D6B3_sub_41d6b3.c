#include <windows.h>

// SYMBOL 0x40586A sub_40586a
// SYMBOL 0x4059B6 cd_stop
// SYMBOL 0x40A770 sub_40a770
// SYMBOL 0x4206B0 sub_4206b0
// SYMBOL 0x420BA2 sub_420ba2
// SYMBOL 0x421D2D sub_421d2d
// SYMBOL 0x4290D0 sub_4290d0
// SYMBOL 0x459EBC g_459ebc
// SYMBOL 0x45A204 g_45a204
// SYMBOL 0x45A250 g_45a250
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45ABBC g_45abbc
// SYMBOL 0x45ABC0 g_45abc0
// SYMBOL 0x45CEF0 g_45cef0

int sub_40586a();
int cd_stop();
int sub_40a770();
int sub_4206b0();
int sub_420ba2();
int sub_421d2d();
int sub_4290d0();
extern int g_459ebc;
extern int g_45a204;
extern int g_45a250;
extern int g_45ab74;
extern int g_45abbc;
extern int g_45abc0;
extern int g_45cef0;

// FUNCTION 0x41D6B3
int sub_41d6b3(void)
{
    int p;
    int a;
    int b;

    g_45ab74 = 11;
    g_45abbc = 0;
    g_45abc0 = 2;
    g_45a250 = 0;
    g_45a204 = 1;
    sub_420ba2();
    sub_4206b0();
    g_45cef0 = 1;
    b = 2;
    p = 0;
    a = 10000;
    while (1) {
        if (g_45ab74 == 9) {
            break;
        }
        if (a != p) {
            sub_421d2d(p, 6, 10);
        }
        b = sub_4290d0(b);
        sub_40a770();
        switch (b) {
        case 0:
            if (--p < 0) {
                p = 45;
            }
            break;
        case 1:
            p++;
            if (p > 45) {
                p = 0;
            }
            break;
        case 2:
            sub_40586a(g_459ebc, p + 1);
            break;
        case 3:
            cd_stop(g_459ebc);
            break;
        }
        if (b == 4) {
            break;
        }
    }
    g_45cef0 = 0;
    sub_4206b0();
    g_45a204 = 0;
    g_45abc0 = 0;
    g_45abbc = 1;
    g_45ab74 = 10;
}
