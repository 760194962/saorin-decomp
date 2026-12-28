#include <windows.h>

// SYMBOL 0x41797E sub_41797e
// SYMBOL 0x43EF78 g_43ef78
// SYMBOL 0x45ACB0 g_45acb0

int sub_41797e();
extern int g_43ef78[];
extern int g_45acb0[];

// FUNCTION 0x41ED43
int sub_41ed43(int a1)
{
    int p;
    int a;

    p = (int)g_45acb0 + a1 * 56;
    *(int *)(p + 8) = g_43ef78[*(int *)(p + 16)];
    (*(int *)(p + 16))++;
    if ((unsigned)*(int *)(p + 16) >= 5) {
        *(int *)(p + 16) = 0;
        a = 10 - *(int *)(p + 28);
        if ((unsigned)((unsigned)sub_41797e(2) % 100) < a + 5) {
            *(int *)(p + 20) = 6;
            *(unsigned *)(p + 44) += (unsigned)sub_41797e(2) % 300;
            return;
        }
        *(int *)(p + 20) = 0;
    }
}
