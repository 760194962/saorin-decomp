#include <windows.h>

// SYMBOL 0x45BD80 g_45bd80
// SYMBOL 0x45C3D0 g_45c3d0
// SYMBOL 0x45C920 g_45c920

extern int g_45bd80;
extern int g_45c3d0;
extern int g_45c920;

// FUNCTION 0x40F8C6
int sub_40f8c6(void)
{
    SetSysColors(20, (int)&g_45bd80, (int)&g_45c3d0);
    DeleteObject(g_45c920);
}
