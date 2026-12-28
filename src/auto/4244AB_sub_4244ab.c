#include <windows.h>

// SYMBOL 0x45AA84 g_45aa84
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4

extern int pad0, pad1, pad2;     // moves the symbols that follow in the compiler's memory
extern int g_45aa84;
extern int g_45aba8;
extern int g_45abc4;

// FUNCTION 0x4244AB
int sub_4244ab(int a1, int a2, int a3, int a4, int a5)
{
    int p;
    int a;
    int b;
    int e;
    int f;
    int c;
    int g;
    int h;
    int i;
    int j;
    int d;

    i = a5;
    c = *(unsigned short *)i;
    g = *(unsigned short *)(i + 2);
    a5 += 4;
    if (c <= 0) {
        return 1;
    }
    if (g <= 0) {
        return 1;
    }
    a1 -= a3;
    a3 = 0;
    a2 -= a4;
    a4 = 0;
    if (a1 >= g_45aba8) {
        return 1;
    }
    if (a2 >= g_45abc4) {
        return 1;
    }
    if (a1 < 0) {
        e = -a1;
        h = a1 + c;
        if (h <= 0) {
            return 1;
        }
        p = 0;
    } else {
        e = 0;
        h = c;
        p = a1;
    }
    d = g_45aba8 - p;
    if (d < h) {
        h = d;
    }
    if (a2 < 0) {
        f = -a2;
        j = a2 + g;
        if (j <= 0) {
            return 1;
        }
        b = 0;
    } else {
        f = 0;
        j = g;
        b = a2;
    }
    d = g_45abc4 - b;
    if (d < j) {
        j = d;
    }
    a5 += c * f + e;
    a = g_45aa84;
    a += g_45aba8 * b + p;
    __asm {
            mov ebx, dword ptr a
            mov esi, dword ptr a5
            mov ecx, dword ptr j
        A_424652:
            push ecx
            mov edx, ebx
            mov edi, esi
            mov ecx, dword ptr h
        A_42465a:
            mov al, byte ptr [esi]
            mov byte ptr [ebx], al
            inc esi
            inc ebx
            loop A_42465a
            mov ebx, edx
            mov esi, edi
            add ebx, dword ptr g_45aba8
            add esi, dword ptr c
            pop ecx
            loop A_424652
    }
}
