#include <windows.h>

// SYMBOL 0x45C920 g_45c920

extern int g_45c920;

// FUNCTION 0x40F8EF
int sub_40f8ef(int a1)
{
    SelectPalette(a1, g_45c920, 0);
    RealizePalette(a1);
}
