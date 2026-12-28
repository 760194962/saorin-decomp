#include <windows.h>

// SYMBOL 0x45CEFC g_45cefc
// SYMBOL 0x45CF00 g_45cf00
// SYMBOL 0x45CF08 g_45cf08

extern int pad0;     // moves the symbols that follow in the compiler's memory
extern int g_45cf00[];
extern int g_45cefc[];
extern int g_45cf08[];

// FUNCTION 0x42890E
int sub_42890e(int a1)
{
    int p;
    int a;
    int b;

    if (!g_45cf08[a1 * 7]) {
        return;
    }
    a = g_45cefc[a1 * 7] * g_45cf00[a1 * 7];
    b = a & 3;
    a >>= 2;
    p = g_45cf08[a1 * 7] + 4;
    __asm {
            mov esi, dword ptr p
            xor eax, eax
            mov ecx, dword ptr a
        A_428986:
            mov dword ptr [esi], eax
            add esi, 4
            loop A_428986
    }
    if (b) {
        __asm {
                mov ecx, dword ptr b
            A_42899a:
                mov byte ptr [esi], al
                inc esi
                loop A_42899a
        }
    }
}
