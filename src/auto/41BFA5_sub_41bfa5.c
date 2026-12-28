#include <windows.h>

// SYMBOL 0x459EA8 g_459ea8

extern int g_459ea8;

// FUNCTION 0x41BFA5
int sub_41bfa5(void)
{
    int p;

    p = GetTickCount();
    return p - g_459ea8;
}
