#include <windows.h>

// SYMBOL 0x45C41F g_45c41f

extern char g_45c41f[];

// FUNCTION 0x40FC76
int sub_40fc76(int a1)
{
    if ((a1 &= 255) && a1 != 255) {
        g_45c41f[a1] = 1;
    }
}
