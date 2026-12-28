#include <windows.h>

// SYMBOL 0x4595A4 g_4595a4
// SYMBOL 0x4595AC g_4595ac
// SYMBOL 0x4595B0 g_4595b0
// SYMBOL 0x4595B4 g_4595b4

extern int g_4595a4;
extern int g_4595ac;
extern int g_4595b0;
extern int g_4595b4;

// FUNCTION 0x429B57
int sub_429b57(int a1, int a2)
{
    switch (a1) {
    case 0:
        break;
    case 1:
        g_4595b0 = 0;
        break;
    }
    if (!a2) {
        g_4595a4 = 0;
        g_4595ac = 0;
    } else {
        g_4595a4 = 1;
    }
    if (a1) {
        g_4595b4 = 0;
    }
}
