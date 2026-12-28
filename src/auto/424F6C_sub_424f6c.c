#include <windows.h>

// SYMBOL 0x417DDF sub_417ddf
// SYMBOL 0x45AA84 g_45aa84
// SYMBOL 0x45ABA0 g_45aba0
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4

int sub_417ddf();
extern int g_45aa84;
extern int g_45aba0;
extern int g_45aba8;
extern int g_45abc4;

// FUNCTION 0x424F6C
int sub_424f6c(void)
{
    sub_417ddf(g_45aba0, g_45aa84, g_45abc4 * g_45aba8);
}
