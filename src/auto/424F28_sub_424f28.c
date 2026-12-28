#include <windows.h>

// SYMBOL 0x45ABA0 g_45aba0
// SYMBOL 0x45ACA0 g_45aca0

extern int g_45aba0;
extern int g_45aca0;

// FUNCTION 0x424F28
int sub_424f28(void)
{
    if (g_45aca0) {
        GlobalUnlock(g_45aca0);
        GlobalFree(g_45aca0);
        g_45aca0 = 0;
        g_45aba0 = 0;
    }
}
