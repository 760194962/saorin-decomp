#include <windows.h>

// SYMBOL 0x45A894 g_45a894
// SYMBOL 0x45A898 g_45a898
// SYMBOL 0x45AA80 g_45aa80
// SYMBOL 0x45AC88 g_45ac88
// SYMBOL 0x45AE08 g_45ae08
// SYMBOL 0x45AE60 g_45ae60

extern int g_45a894;
extern int g_45a898;
extern int g_45aa80;
extern int g_45ac88;
extern int g_45ae08;
extern int g_45ae60;

// FUNCTION 0x41AE9E
int sub_41ae9e(void)
{
    g_45a898 = GetSystemMetrics(32);
    g_45a894 = GetSystemMetrics(33);
    g_45ac88 = GetSystemMetrics(4);
    g_45aa80 = GetSystemMetrics(15);
    g_45ae60 = GetSystemMetrics(0);
    g_45ae08 = GetSystemMetrics(1);
}
