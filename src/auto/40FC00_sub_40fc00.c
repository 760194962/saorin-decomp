#include <windows.h>

// SYMBOL 0x45C420 g_45c420

extern char g_45c420[];

// FUNCTION 0x40FC00
int sub_40fc00(unsigned char a1)
{
    int p;

    if (!a1) {
        for (p = 0; p < 256; p++) {
            g_45c420[p] = 0;
        }
        return;
    }
    for (p = 0; p < 256; p++) {
        g_45c420[p] = 1;
    }
}
