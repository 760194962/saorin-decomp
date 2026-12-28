#include <windows.h>

// SYMBOL 0x41797E sub_41797e

int sub_41797e();

// FUNCTION 0x417BCD
int sub_417bcd(int a1)
{
    int p;
    int a;

    p = 0;
    for (a = 0; (unsigned)a < a1; a++) {
        p += sub_41797e(2) & 1;
    }
    return p;
}
