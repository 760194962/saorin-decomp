#include <windows.h>

// SYMBOL 0x41797E sub_41797e
// SYMBOL 0x43EF48 g_43ef48
// SYMBOL 0x45ACB0 g_45acb0

int sub_41797e();
extern int g_43ef48[];
extern int g_45acb0[];

// FUNCTION 0x41EC49
int sub_41ec49(int a1)
{
    int p;

    p = (int)g_45acb0 + a1 * 56;
    *(int *)(p + 8) = g_43ef48[*(int *)(p + 16)];
    (*(int *)(p + 16))++;
    if ((unsigned)*(int *)(p + 16) >= 12) {
        *(int *)(p + 16) = 0;
        if ((unsigned)*(int *)(p + 24) > *(int *)(p + 44)) {
            *(unsigned *)(p + 24) += (unsigned)sub_41797e(2) % 50 + *(int *)(p + 24) * 4;
            *(int *)(p + 20) = 5;
        } else {
            *(int *)(p + 36) += *(int *)(p + 40);
            if ((unsigned)*(int *)(p + 36) > *(int *)(p + 32)) {
                *(int *)(p + 36) = *(int *)(p + 32);
            }
            (*(int *)(p + 24))++;
        }
        return;
    }
    *(int *)(p + 36) += *(int *)(p + 40);
    if ((unsigned)*(int *)(p + 36) > *(int *)(p + 32)) {
        *(int *)(p + 36) = *(int *)(p + 32);
    }
    (*(int *)(p + 24))++;
}
