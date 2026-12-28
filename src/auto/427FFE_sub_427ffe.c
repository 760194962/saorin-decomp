#include <windows.h>

// SYMBOL 0x45A718 g_45a718

extern char g_45a718;

// FUNCTION 0x427FFE
int sub_427ffe(int a1)
{
    if (a1 >= 256) {
        a1 = 0;
    }
    g_45a718 = *(char *)&a1;
}
