#include <windows.h>

// SYMBOL 0x409F95 sub_409f95
// SYMBOL 0x40FB42 sub_40fb42
// SYMBOL 0x41BADE sub_41bade
// SYMBOL 0x423610 sub_423610
// SYMBOL 0x45A214 g_45a214
// SYMBOL 0x45A218 g_45a218
// SYMBOL 0x45A24C g_45a24c
// SYMBOL 0x45A264 g_45a264
// SYMBOL 0x45AACC g_45aacc
// SYMBOL 0x45AAF4 g_45aaf4
// SYMBOL 0x45AB98 g_45ab98
// SYMBOL 0x45AC50 g_45ac50
// SYMBOL 0x45AC54 g_45ac54
// SYMBOL 0x45AC58 g_45ac58
// SYMBOL 0x45B280 g_45b280
// SYMBOL 0x45B288 g_45b288

int sub_409f95();
int sub_40fb42();
int sub_41bade();
int sub_423610();
extern int g_45a214;
extern int g_45a218;
extern int g_45a24c;
extern int g_45a264;
extern int g_45aacc;
extern int g_45aaf4;
extern int g_45ab98;
extern int g_45ac50;
extern int g_45ac54;
extern int g_45ac58;
extern int g_45b280;
extern int g_45b288;

// FUNCTION 0x41B648
int sub_41b648(void)
{
    if (sub_423610("saorin01.pak", "saoback.mpi", 1, (int)&g_45a214)) {
        g_45a218 = GlobalLock(g_45a214);
    }
    if (sub_423610("saorin01.pak", "saoback.cip", 1, (int)&g_45b280)) {
        g_45b288 = GlobalLock(g_45b280);
    }
    switch (g_45ab98) {
    case 0:
        sub_40fb42("saorin01.pak", "saoback.c16");
        break;
    case 1:
        sub_40fb42("saorin01.pak", "saoback2.c16");
        break;
    case 2:
        sub_40fb42("saorin01.pak", "saoback3.c16");
        break;
    case 3:
        sub_40fb42("saorin01.pak", "saoback4.c16");
        break;
    default:
        sub_40fb42("saorin01.pak", "saoback.c16");
        break;
        break;
    }
    if (sub_423610("saorin01.pak", "saomenu.spr", 1, (int)&g_45aacc)) {
        g_45a264 = GlobalLock(g_45aacc);
    }
    if (sub_423610("saorin01.pak", "saomenu.cip", 1, (int)&g_45a24c)) {
        g_45aaf4 = GlobalLock(g_45a24c);
    }
    sub_40fb42("saorin01.pak", "saomenu.c16");
    sub_40fb42("saorin01.pak", "saosys.c16");
    sub_409f95();
    g_45ac50 = sub_41bade(6, 1);
    g_45ac54 = sub_41bade(7, 1);
    g_45ac58 = sub_41bade(11, 1);
}
