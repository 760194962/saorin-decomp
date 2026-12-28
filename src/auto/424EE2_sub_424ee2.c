#include <windows.h>

// SYMBOL 0x45ABA0 g_45aba0
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4
// SYMBOL 0x45ACA0 g_45aca0

extern int g_45aba0;
extern int g_45aba8;
extern int g_45abc4;
extern int g_45aca0;

// FUNCTION 0x424EE2
int sub_424ee2(void)
{
    if (!g_45aba0) {
        g_45aca0 = GlobalAlloc(8258, g_45abc4 * g_45aba8);
        g_45aba0 = GlobalLock(g_45aca0);
    }
}
