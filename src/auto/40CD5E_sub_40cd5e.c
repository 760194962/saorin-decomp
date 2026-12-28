#include <windows.h>

// SYMBOL 0x40A770 sub_40a770
// SYMBOL 0x4206B0 sub_4206b0
// SYMBOL 0x420C96 sub_420c96
// SYMBOL 0x45A204 g_45a204
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45ABBC g_45abbc

int sub_40a770();
int sub_4206b0();
int sub_420c96();
extern int g_45a204;
extern int g_45ab74;
extern int g_45abbc;

// FUNCTION 0x40CD5E
int sub_40cd5e(int a1)
{
    int p;

    g_45ab74 = 11;
    switch (a1) {
    case 0:
        sub_420c96(120);
        break;
    case 1:
        sub_420c96(121);
        break;
    case 2:
        sub_420c96(122);
        break;
    case 3:
        sub_420c96(123);
        break;
    }
    if (g_45ab74 == 9) {
        g_45ab74 = 10;
        return;
    }
    sub_4206b0();
    g_45abbc = 0;
    g_45a204 = 1;
    sub_40a770();
    switch (a1) {
    case 0:
        for (p = 130; p <= 138; p++) {
            sub_420c96(p);
        }
        break;
    case 1:
        for (p = 139; p <= 151; p++) {
            sub_420c96(p);
        }
        break;
    case 2:
        for (p = 152; p <= 160; p++) {
            sub_420c96(p);
        }
        break;
    case 3:
        for (p = 161; p <= 172; p++) {
            sub_420c96(p);
        }
        break;
    }
    sub_4206b0();
    g_45a204 = 0;
    g_45abbc = 1;
    g_45ab74 = 10;
}
