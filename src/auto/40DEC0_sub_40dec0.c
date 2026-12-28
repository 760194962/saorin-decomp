#include <windows.h>

// SYMBOL 0x41F7D0 str_printf
// SYMBOL 0x427E98 sub_427e98
// SYMBOL 0x42890E sub_42890e
// SYMBOL 0x45A2B8 g_money

int str_printf();
int sub_427e98();
int sub_42890e();
extern int g_money;

// FUNCTION 0x40DEC0
int sub_40dec0(void)
{
    int p[13];

    sub_42890e(4);
    str_printf((int)p, "%d", g_money);
    sub_427e98((int)p, 0, 0, 66, 67, 24, 4);
}
