#include <windows.h>

// SYMBOL 0x41F7D0 str_printf
// SYMBOL 0x43E9B0 g_43e9b0
// SYMBOL 0x43E9CC g_43e9cc
// SYMBOL 0x43EA00 g_43ea00

int str_printf();
extern int g_43e9b0[];
extern int g_43e9cc[];
extern char g_43ea00[];

// FUNCTION 0x41BCF0
int sub_41bcf0(int a1)
{
    int p;
    int a;
    int b;
    int c;

    GetSystemTime((int)&c);
    str_printf(a1, "%d %s %d (%s) %02d:%02d:%02d", c & 65535, g_43e9cc[*(unsigned short *)((char *)&c + 2)], *(unsigned short *)((char *)&b + 2), g_43e9b0[b & 65535], g_43ea00[a & 65535], *(unsigned short *)((char *)&a + 2), p & 65535);
}
