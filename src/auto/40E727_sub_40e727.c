#include <windows.h>

// SYMBOL 0x45A8A8 g_45a8a8

extern int g_45a8a8[];

// FUNCTION 0x40E727
int sub_40e727(void)
{
    int p;

    for (p = 0; p < 24; p++) {
        if (!g_45a8a8[p * 5]) {
            return 0;
        }
    }
    return 1;
}
