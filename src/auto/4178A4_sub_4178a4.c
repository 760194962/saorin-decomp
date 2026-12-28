#include <windows.h>

// SYMBOL 0x43D498 g_43d498

extern unsigned char g_43d498[];

// FUNCTION 0x4178A4
int sub_4178a4(int a1)
{
    int p;
    int a;

    a1 += 90;
    while (a1 > 360) {
        a1 -= 360;
    }
    p = a1;
    if (p > 180) {
        p -= 180;
    }
    if (p > 90) {
        p = 180 - p;
    }
    a = g_43d498[p] * 128;
    if (a1 > 180) {
        a = -a;
    }
    return a;
}
