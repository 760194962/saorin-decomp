#include <windows.h>

// SYMBOL 0x409F95 sub_409f95
// SYMBOL 0x40FB42 sub_40fb42
// SYMBOL 0x41F3C0 sub_41f3c0
// SYMBOL 0x423610 sub_423610
// SYMBOL 0x45A770 g_45a770
// SYMBOL 0x45AA8C g_45aa8c
// SYMBOL 0x45AA90 g_45aa90
// SYMBOL 0x45AAFC g_45aafc
// SYMBOL 0x45AB90 g_45ab90
// SYMBOL 0x45ABAC g_45abac
// SYMBOL 0x45AC98 g_45ac98
// SYMBOL 0x45ACA8 g_45aca8
// SYMBOL 0x45ADE0 g_45ade0
// SYMBOL 0x45ADE4 g_45ade4
// SYMBOL 0x45ADE8 g_45ade8
// SYMBOL 0x45ADEC g_45adec

int sub_409f95();
int sub_40fb42();
int sub_41f3c0();
int sub_423610();
extern int g_45a770;
extern int g_45aa8c;
extern int g_45aa90;
extern int g_45aafc;
extern int g_45ab90;
extern int g_45abac;
extern int g_45ac98;
extern int g_45aca8;
extern int g_45ade0;
extern int g_45ade4;
extern int g_45ade8;
extern int g_45adec;

// FUNCTION 0x41F14B
int sub_41f14b(void)
{
    if (sub_423610("breakdwn.pak", "brkback.mpi", 1, (int)&g_45ab90)) {
        g_45aca8 = GlobalLock(g_45ab90);
    }
    if (sub_423610("breakdwn.pak", "brkback.cip", 1, (int)&g_45abac)) {
        g_45aafc = GlobalLock(g_45abac);
    }
    sub_40fb42("breakdwn.pak", "brkback.c16");
    if (sub_423610("breakdwn.pak", "brkcard.spr", 1, (int)&g_45ac98)) {
        g_45a770 = GlobalLock(g_45ac98);
    }
    if (sub_423610("breakdwn.pak", "brkcard.cip", 1, (int)&g_45aa8c)) {
        g_45aa90 = GlobalLock(g_45aa8c);
    }
    sub_40fb42("breakdwn.pak", "brkcard.c16");
    sub_40fb42("breakdwn.pak", "brksys.c16");
    sub_409f95();
    g_45ade0 = sub_41f3c0(6, 1);
    g_45ade4 = sub_41f3c0(7, 1);
    g_45ade8 = sub_41f3c0(11, 1);
    g_45adec = sub_41f3c0(12, 1);
}
