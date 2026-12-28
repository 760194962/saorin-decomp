#include <windows.h>

// SYMBOL 0x459844 g_459844
// SYMBOL 0x459A80 g_459a80
// SYMBOL 0x45A2D0 g_45a2d0
// SYMBOL 0x45A2D1 g_45a2d1
// SYMBOL 0x45A2D2 g_45a2d2
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4

extern int pad0, pad1, pad2;     // moves the symbols that follow in the compiler's memory
extern int g_459844;
extern int g_459a80;
extern char g_45a2d0[];
extern char g_45a2d1[];
extern char g_45a2d2[];
extern int g_45aba8;
extern int g_45abc4;

// FUNCTION 0x424B1A
int sub_424b1a(void)
{
    int p;
    int a;
    int b;
    int c;

    b = (int)&g_459a80;
    p = b + 40;
    g_459844 = b;
    c = 0 - g_45aba8 & 3;
    *(int *)b = 40;
    *(int *)(b + 4) = g_45aba8;
    *(int *)(b + 8) = g_45abc4;
    *(short *)(b + 12) = 1;
    *(short *)(b + 14) = 8;
    *(int *)(b + 16) = 0;
    *(int *)(b + 20) = (g_45aba8 + c) * g_45abc4;
    *(int *)(b + 24) = 0;
    *(int *)(b + 28) = 0;
    *(int *)(b + 32) = 0;
    *(int *)(b + 36) = 0;
    for (a = 0; a < 256; a++) {
        *(char *)p = g_45a2d2[a * 4];
        *(char *)(p + 1) = g_45a2d1[a * 4];
        *(char *)(p + 2) = g_45a2d0[a * 4];
        *(char *)(p + 3) = 0;
        p += 4;
    }
}
