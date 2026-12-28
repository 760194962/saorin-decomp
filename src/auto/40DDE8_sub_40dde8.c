#include <windows.h>

// SYMBOL 0x41F7D0 str_printf
// SYMBOL 0x427E98 sub_427e98
// SYMBOL 0x42890E sub_42890e
// SYMBOL 0x43CDB8 g_43cdb8
// SYMBOL 0x45AE14 g_bets
// SYMBOL 0x45AE3C g_45ae3c

int str_printf();
int sub_427e98();
int sub_42890e();
extern int g_43cdb8[];
extern int g_bets[];
extern int g_45ae3c[];

// FUNCTION 0x40DDE8
int sub_40dde8(void)
{
    int p[3];
    int a;

    sub_42890e(2);
    sub_42890e(3);
    for (a = 0; a < 5; a++) {
        str_printf((int)p, "%2d", g_bets[a * 2]);
        sub_427e98((int)p, 0, g_43cdb8[a], 66, 67, 16, 2);
    }
    for (a = 0; a < 5; a++) {
        str_printf((int)p, "%2d", g_45ae3c[a * 2]);
        sub_427e98((int)p, 0, g_43cdb8[a], 66, 67, 16, 3);
    }
}
