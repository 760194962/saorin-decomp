#include <windows.h>

// SYMBOL 0x45A2D0 g_45a2d0
// SYMBOL 0x45C920 g_45c920

extern int g_45a2d0;
extern int g_45c920;

// FUNCTION 0x40F99A
int sub_40f99a(void)
{
    SetPaletteEntries(g_45c920, 0, 256, (int)&g_45a2d0);
}
