#include <windows.h>

// SYMBOL 0x45ACB0 g_45acb0

extern int g_45acb0[];

// FUNCTION 0x4271EF
int sub_4271ef(int a1)
{
    int p;
    int a;

    for (a = 0; a < 5; a++) {
        p = (int)g_45acb0 + a * 56;
        switch (a1) {
        case 0:
            *(int *)(p + 12) = a + 65;
            break;
        case 1:
        case 2:
            *(int *)(p + 12) = a1 + 69;
            break;
        default:
            *(int *)(p + 12) = 1000;
            break;
            break;
        }
    }
}
