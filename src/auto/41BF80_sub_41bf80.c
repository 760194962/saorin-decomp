#include <windows.h>

// SYMBOL 0x459EB8 g_459eb8

extern int g_459eb8;

// FUNCTION 0x41BF80
int sub_41bf80(void)
{
    int p;

    p = GetTickCount();
    return p - g_459eb8;
}
