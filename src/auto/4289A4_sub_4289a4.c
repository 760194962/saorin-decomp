#include <windows.h>

// SYMBOL 0x45CEFC g_45cefc
// SYMBOL 0x45CF00 g_45cf00
// SYMBOL 0x45CF08 g_45cf08

extern int g_45cefc[];
extern int g_45cf00[];
extern int g_45cf08[];

// FUNCTION 0x4289A4
int sub_4289a4(int a1, int a2, int a3, int a4, int a5, char a6, int a7)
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

    if (!g_45cf08[a7 * 7]) {
        return 1;
    }
    c = *(unsigned short *)a5;
    a5 += 2;
    g = *(unsigned short *)a5;
    a5 += 2;
    if (c <= 0) {
        return 0;
    }
    if (g <= 0) {
        return 0;
    }
    a1 -= a3;
    a3 = 0;
    a2 -= a4;
    a4 = 0;
    if (g_45cefc[a7 * 7] <= a1) {
        return 1;
    }
    if (g_45cf00[a7 * 7] <= a2) {
        return 1;
    }
    if (a1 < 0) {
        e = -a1;
        i = a1 + c;
        if (i <= 0) {
            return 1;
        }
        p = 0;
    } else {
        e = 0;
        i = c;
        p = a1;
    }
    d = g_45cefc[a7 * 7] - p;
    if (d < i) {
        i = d;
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
    d = g_45cf00[a7 * 7] - b;
    if (d < j) {
        j = d;
    }
    a5 += c * f + e;
    a = g_45cf08[a7 * 7] + 4;
    a += g_45cefc[a7 * 7] * b + p;
    h = g_45cefc[a7 * 7];
    __asm {
            mov ebx, dword ptr a
            mov esi, dword ptr a5
            mov ah, byte ptr a6
            mov ecx, dword ptr j
        A_428bc6:
            push ecx
            mov edx, ebx
            mov edi, esi
            mov ecx, dword ptr i
        A_428bce:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_428bda
            mov byte ptr [ebx], ah
        A_428bda:
            inc esi
            inc ebx
            loop A_428bce
            mov ebx, edx
            mov esi, edi
            add ebx, dword ptr h
            add esi, dword ptr c
            pop ecx
            loop A_428bc6
    }
}
