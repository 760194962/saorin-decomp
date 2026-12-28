#include <windows.h>

// SYMBOL 0x4174C0 sub_4174c0

int sub_4174c0();

// FUNCTION 0x41770F
int sub_41770f(int a1, int a2, int a3, int a4, int a5)
{
    int p;

    if (a4 < a2) {
        a2 = a4;
    }
    for (p = a2; p <= a4; p++) {
        sub_4174c0(a1, p, a3, p, a5);
    }
}
