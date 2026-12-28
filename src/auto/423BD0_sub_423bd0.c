#include <windows.h>

// SYMBOL 0x45A208 g_45a208
// SYMBOL 0x45AA84 g_45aa84
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4

extern unsigned char g_45a208;
extern int g_45aa84;
extern int g_45aba8;
extern int g_45abc4;

// FUNCTION 0x423BD0
int sub_423bd0(void)
{
    int p;
    int a;
    int b;

    p = g_45a208;
    p <<= 8;
    p |= g_45a208;
    p <<= 8;
    p |= g_45a208;
    p <<= 8;
    p |= g_45a208;
    a = g_45aa84;
    b = g_45abc4 * g_45aba8;
    b >>= 2;
    __asm {
            pushf
            cld
            mov edi, dword ptr a
            mov eax, dword ptr p
            mov ecx, dword ptr b
        A_423c34:
            stosd
            loop A_423c34
            popf
    }
}
