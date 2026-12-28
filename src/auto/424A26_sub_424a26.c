#include <windows.h>

// SYMBOL 0x4596F4 g_4596f4
// SYMBOL 0x459850 g_459850
// SYMBOL 0x45A710 g_text_dc
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4

extern int pad0, pad1, pad2, pad3, pad4;     // moves the symbols that follow in the compiler's memory
extern int g_4596f4;
extern int g_459850;
extern int g_text_dc;
extern int g_45aba8;
extern int g_45abc4;

// FUNCTION 0x424A26
int sub_424a26(void)
{
    int p;
    int a;
    int b;
    int c;

    a = (int)&g_459850;
    p = a + 40;
    g_4596f4 = a;
    c = 0 - g_45aba8 & 3;
    *(int *)a = 40;
    *(int *)(a + 4) = g_45aba8;
    *(int *)(a + 8) = g_45abc4;
    *(short *)(a + 12) = 1;
    *(short *)(a + 14) = 8;
    *(int *)(a + 16) = 0;
    *(int *)(a + 20) = (g_45aba8 + c) * g_45abc4;
    *(int *)(a + 24) = 0;
    *(int *)(a + 28) = 0;
    *(int *)(a + 32) = 0;
    *(int *)(a + 36) = 0;
    *(short *)p = 0;
    p += 2;
    for (b = 0; b < 255; b++) {
        *(short *)p = b;
        p += 2;
    }
    SetStretchBltMode(g_text_dc, 3);
}
