#include <windows.h>

// SYMBOL 0x41F7D0 str_printf
// SYMBOL 0x427E98 sub_427e98
// SYMBOL 0x42890E sub_42890e
// SYMBOL 0x43CDB8 g_43cdb8
// SYMBOL 0x45AE10 g_45ae10
// SYMBOL 0x45AE38 g_45ae38

int str_printf();
int sub_427e98();
int sub_42890e();
extern int g_43cdb8[];
extern int g_45ae10[];
extern int g_45ae38[];

// FUNCTION 0x40DD10
int sub_40dd10(void)
{
    int p[3];
    int a;

    sub_42890e(0);
    sub_42890e(1);
    for (a = 0; a < 5; a++) {
        str_printf((int)p, "%2d", g_45ae10[a * 2]);
        sub_427e98((int)p, 0, g_43cdb8[a], 68, 69, 16, 0);
    }
    for (a = 0; a < 5; a++) {
        str_printf((int)p, "%2d", g_45ae38[a * 2]);
        sub_427e98((int)p, 0, g_43cdb8[a], 68, 69, 16, 1);
    }
}
