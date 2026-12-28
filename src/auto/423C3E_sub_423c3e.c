#include <windows.h>

// SYMBOL 0x45AA84 g_45aa84
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4
// SYMBOL 0x45AC90 g_45ac90

extern int g_45aa84;
extern int g_45aba8;
extern int g_45abc4;
extern int g_45ac90;

// FUNCTION 0x423C3E
int sub_423c3e(void)
{
    int p;
    int a;
    int b;
    int c;

    if (g_45ac90 == 1) {
        return;
    }
    p = g_45aa84;
    a = (g_45abc4 - 1) * g_45aba8;
    b = g_45aba8 >> 2;
    c = g_45abc4 >> 1;
    __asm {
            mov esi, dword ptr p
            mov edi, esi
            add edi, dword ptr a
            mov ecx, dword ptr c
        A_423c92:
            mov edx, ecx
            mov ecx, dword ptr b
            push esi
            push edi
        A_423c99:
            mov eax, dword ptr [esi]
            mov ebx, dword ptr ds:[edi]
            mov dword ptr [esi], ebx
            mov dword ptr ds:[edi], eax
            add esi, 4
            add edi, 4
            loop A_423c99
            pop edi
            sub edi, dword ptr g_45aba8
            pop esi
            add esi, dword ptr g_45aba8
            mov ecx, edx
            loop A_423c92
    }
}
