#include <windows.h>

// SYMBOL 0x45ABB0 g_45abb0

extern char g_45abb0;

// FUNCTION 0x427FD7
int sub_427fd7(int a1)
{
    if (a1 >= 256) {
        a1 = 0;
    }
    g_45abb0 = *(char *)&a1;
}
