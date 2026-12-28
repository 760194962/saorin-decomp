#include <windows.h>

// SYMBOL 0x43D5A8 g_43d5a8
// SYMBOL 0x43D5AA g_43d5aa
// SYMBOL 0x43D5AC g_43d5ac

extern short g_43d5a8[];
extern short g_43d5aa[];
extern short g_43d5ac[];

// FUNCTION 0x418DAB
int sub_418dab(int a1, int a2)
{
    int p;

    if (a2 < 0) {
        *(char *)(a1 + 2) = -1;
        *(char *)(a1 + 1) = *(char *)(a1 + 2);
        *(char *)a1 = *(char *)(a1 + 1);
        return;
    }
    p = a2 / 5;
    if (p < 5) {
        *(char *)a1 = g_43d5a8[p * 3] + *(unsigned char *)a1;
        *(char *)(a1 + 1) = g_43d5aa[p * 3] + *(unsigned char *)(a1 + 1);
        *(char *)(a1 + 2) = g_43d5ac[p * 3] + *(unsigned char *)(a1 + 2);
    }
}
