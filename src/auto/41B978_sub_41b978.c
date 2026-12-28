#include <windows.h>

// SYMBOL 0x409F95 sub_409f95
// SYMBOL 0x40FB42 sub_40fb42
// SYMBOL 0x45AB98 g_45ab98

int sub_409f95();
int sub_40fb42();
extern int g_45ab98;

// FUNCTION 0x41B978
int sub_41b978(int a1)
{
    g_45ab98 = a1;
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
    case 4:
        sub_40fb42("saorin01.pak", "saoback5.c16");
        break;
    case 5:
        sub_40fb42("saorin01.pak", "saoback6.c16");
        break;
    case 6:
        sub_40fb42("saorin01.pak", "saoback7.c16");
        break;
    case 7:
        sub_40fb42("saorin01.pak", "saoback8.c16");
        break;
    case 8:
        sub_40fb42("saorin01.pak", "saoback9.c16");
        break;
    case 9:
        sub_40fb42("saorin01.pak", "saobacka.c16");
        break;
    default:
        sub_40fb42("saorin01.pak", "saoback.c16");
        break;
        break;
    }
    sub_409f95();
}
