#include <windows.h>

// SYMBOL 0x45AA84 g_45aa84
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4

extern int pad0, pad1, pad2, pad3, pad4, pad5, pad6, pad7, pad8, pad9, pad10, pad11;     // moves the symbols that follow in the compiler's memory
extern int g_45aa84;
extern int g_45aba8;
extern int g_45abc4;

// FUNCTION 0x4242FE
int sub_4242fe(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int g;

    if (a6 <= 0) {
        return 1;
    }
    if (a7 <= 0) {
        return 1;
    }
    a1 -= a3;
    a3 = 0;
    a2 -= a4;
    a4 = 0;
    if (g_45aba8 <= a1) {
        return 1;
    }
    if (g_45abc4 <= a2) {
        return 1;
    }
    if (a1 < 0) {
        d = -a1;
        f = a6 + a1;
        if (f <= 0) {
            return 1;
        }
        p = 0;
    } else {
        d = 0;
        f = a6;
        p = a1;
    }
    c = g_45aba8 - p;
    if (f > c) {
        f = c;
    }
    if (a2 < 0) {
        e = -a2;
        g = a7 + a2;
        if (g <= 0) {
            return 1;
        }
        b = 0;
    } else {
        e = 0;
        g = a7;
        b = a2;
    }
    c = g_45abc4 - b;
    if (g > c) {
        g = c;
    }
    a5 += e * a6 + d;
    a = g_45aa84;
    a += g_45aba8 * b + p;
    __asm {
            mov ebx, dword ptr a
            mov esi, dword ptr a5
            mov ecx, dword ptr g
        A_424486:
            push ecx
            mov edx, ebx
            mov edi, esi
            mov ecx, dword ptr f
        A_42448e:
            mov al, byte ptr [esi]
            mov byte ptr [ebx], al
            inc esi
            inc ebx
            loop A_42448e
            mov ebx, edx
            mov esi, edi
            add ebx, dword ptr g_45aba8
            add esi, dword ptr a6
            pop ecx
            loop A_424486
    }
}
