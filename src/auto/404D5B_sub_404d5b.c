#include <windows.h>

// SYMBOL 0x404FE1 sub_404fe1
// SYMBOL 0x409F95 sub_409f95
// SYMBOL 0x40FB42 sub_40fb42
// SYMBOL 0x423610 sub_423610
// SYMBOL 0x45A210 g_45a210
// SYMBOL 0x45A240 g_45a240
// SYMBOL 0x45A2C0 g_45a2c0
// SYMBOL 0x45A6E0 g_45a6e0
// SYMBOL 0x45A6EC g_45a6ec
// SYMBOL 0x45AAA0 g_45aaa0
// SYMBOL 0x45AAA4 g_45aaa4
// SYMBOL 0x45AAA8 g_45aaa8
// SYMBOL 0x45AAAC g_45aaac
// SYMBOL 0x45AAB0 g_45aab0
// SYMBOL 0x45AAD0 g_45aad0
// SYMBOL 0x45AC78 g_45ac78
// SYMBOL 0x45AC9C g_45ac9c

int sub_404fe1();
int sub_409f95();
int sub_40fb42();
int sub_423610();
extern int g_45a210;
extern int g_45a240;
extern int g_45a2c0;
extern int g_45a6e0;
extern int g_45a6ec;
extern int g_45aaa0;
extern int g_45aaa4;
extern int g_45aaa8;
extern int g_45aaac;
extern int g_45aab0;
extern int g_45aad0;
extern int g_45ac78;
extern int g_45ac9c;

// FUNCTION 0x404D5B
int sub_404d5b(void)
{
    if (sub_423610("namahamu.pak", "namaback.mpi", 1, (int)&g_45ac78)) {
        g_45ac9c = GlobalLock(g_45ac78);
    }
    if (sub_423610("namahamu.pak", "namaback.cip", 1, (int)&g_45aad0)) {
        g_45a2c0 = GlobalLock(g_45aad0);
    }
    sub_40fb42("namahamu.pak", "namaback.c16");
    if (sub_423610("namahamu.pak", "namahamu.spr", 1, (int)&g_45a6ec)) {
        g_45a6e0 = GlobalLock(g_45a6ec);
    }
    if (sub_423610("namahamu.pak", "namahamu.cip", 1, (int)&g_45a210)) {
        g_45a240 = GlobalLock(g_45a210);
    }
    sub_40fb42("namahamu.pak", "namahamu.c16");
    sub_40fb42("namahamu.pak", "namasys.c16");
    sub_409f95();
    g_45aaa0 = sub_404fe1(6, 1);
    g_45aaa4 = sub_404fe1(5, 1);
    g_45aaa8 = sub_404fe1(7, 1);
    g_45aaac = sub_404fe1(8, 1);
    g_45aab0 = sub_404fe1(9, 1);
}
