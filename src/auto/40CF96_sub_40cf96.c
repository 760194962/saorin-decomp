#include <windows.h>

// SYMBOL 0x407046 sub_407046
// SYMBOL 0x41F7D0 str_printf
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45C930 g_45c930
// SYMBOL 0x45C934 g_45c934
// SYMBOL 0x45C938 g_45c938
// SYMBOL 0x45C93C g_45c93c

int sub_407046();
int str_printf();
extern int g_45ab74;
extern int g_45c930;
extern int g_45c934;
extern int g_45c938;
extern int g_45c93c;

// FUNCTION 0x40CF96
int sub_40cf96(int a1)
{
    int p[13];

    if (g_45ab74 == 9) {
        return;
    }
    str_printf((int)p, "old%03d.grp", a1);
    sub_407046("saorin04.pak", (int)p, 0);
    g_45c934 = 1;
    g_45c930 = 1;
    g_45c938 = 104;
    g_45c93c = 24;
}
