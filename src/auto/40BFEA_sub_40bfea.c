#include <windows.h>

// SYMBOL 0x40586A sub_40586a
// SYMBOL 0x4059B6 cd_stop
// SYMBOL 0x407560 sub_407560
// SYMBOL 0x409820 sub_409820
// SYMBOL 0x4098CC sub_4098cc
// SYMBOL 0x40A770 sub_40a770
// SYMBOL 0x41B648 sub_41b648
// SYMBOL 0x41B823 sub_41b823
// SYMBOL 0x4205A0 sub_4205a0
// SYMBOL 0x420745 sub_420745
// SYMBOL 0x420A42 sub_420a42
// SYMBOL 0x423BD0 sub_423bd0
// SYMBOL 0x424C2C sub_424c2c
// SYMBOL 0x459EBC g_459ebc
// SYMBOL 0x45AAD8 g_45aad8
// SYMBOL 0x45AB74 g_45ab74

int sub_40586a();
int cd_stop();
int sub_407560();
int sub_409820();
int sub_4098cc();
int sub_40a770();
int sub_41b648();
int sub_41b823();
int sub_4205a0();
int sub_420745();
int sub_420a42();
int sub_423bd0();
int sub_424c2c();
extern int g_459ebc;
extern int g_45aad8;
extern int g_45ab74;

// FUNCTION 0x40BFEA
int sub_40bfea(void)
{
    int p;

    g_45ab74 = 11;
    sub_4098cc(5);
    sub_423bd0();
    sub_424c2c();
    sub_420745();
    sub_41b823();
    cd_stop(g_459ebc);
    p = LoadMenuA(g_45aad8, 102);
    SetMenu(g_459ebc, p);
    sub_407560();
    p = LoadMenuA(g_45aad8, 101);
    SetMenu(g_459ebc, p);
    sub_40586a(g_459ebc, 12);
    sub_41b648();
    sub_4205a0();
    sub_420a42(4);
    sub_4098cc(0);
    sub_40a770();
    sub_409820(5);
    g_45ab74 = 10;
}
