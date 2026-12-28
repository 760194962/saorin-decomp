#include <windows.h>

// SYMBOL 0x41AE9E sub_41ae9e
// SYMBOL 0x459EBC g_459ebc
// SYMBOL 0x45A894 g_45a894
// SYMBOL 0x45A898 g_45a898
// SYMBOL 0x45AA80 g_45aa80
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4
// SYMBOL 0x45AC88 g_45ac88
// SYMBOL 0x45AE08 g_45ae08
// SYMBOL 0x45AE60 g_45ae60

int sub_41ae9e();
extern int g_459ebc;
extern int g_45a894;
extern int g_45a898;
extern int g_45aba8;
extern int g_45ac88;
extern int g_45aa80;
extern int g_45abc4;
extern int g_45ae08;
extern int g_45ae60;

// FUNCTION 0x41ADEC
int sub_41adec(void)
{
    int p;
    int a;
    int b;
    int c;

    sub_41ae9e();
    p = g_45a898 * 2 + g_45aba8;
    a = g_45a894 * 2 + g_45abc4 + g_45aa80 + g_45ac88;
    b = g_45ae60 - p;
    c = g_45ae08 - a;
    if (b >= 0) {
        b >>= 1;
    } else {
        b = -(-b >> 1);
    }
    if (c >= 0) {
        c >>= 1;
    } else {
        c = -g_45a894;
    }
    SetWindowPos(g_459ebc, 0, b, c, p, a, 64);
}
