#include <windows.h>

// SYMBOL 0x405E55 sub_405e55
// SYMBOL 0x41F7D0 str_printf

int sub_405e55();
int str_printf();

// FUNCTION 0x404FE1
int sub_404fe1(int a1, int a2)
{
    int p[50];
    int a;

    str_printf((int)p, "doz%03d.wav", a1);
    a = sub_405e55("pcm.pak", (int)p, a2);
    return a;
}
