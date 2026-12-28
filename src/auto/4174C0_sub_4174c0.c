#include <windows.h>

// SYMBOL 0x408230 sub_408230
// SYMBOL 0x45AA84 g_45aa84
// SYMBOL 0x45ABA8 g_45aba8

int sub_408230();
extern int pad0, pad1, pad2, pad3, pad4, pad5, pad6, pad7, pad8, pad9, pad10;     // moves the symbols that follow in the compiler's memory
extern int g_45aa84;
extern int g_45aba8;

// FUNCTION 0x4174C0
int sub_4174c0(int a1, int a2, int a3, int a4, char a5)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int g;

    if (sub_408230((int)&a1, (int)&a2, (int)&a3, (int)&a4) == 1) {
        return;
    }
    b = a3 - a1;
    if (b < 0) {
        b = -b;
        d = -1;
    } else {
        d = 1;
    }
    e = a4 - a2;
    if (e < 0) {
        e = -e;
        f = -g_45aba8;
    } else {
        f = g_45aba8;
    }
    p = g_45aba8 * a2 + a1 + g_45aa84;
    if (!e) {
        if (!b) {
            *(char *)p = a5;
        } else {
            __asm {
                    pushf
                    cld
                    mov edi, dword ptr p
                    mov ecx, dword ptr b
                    mov bl, byte ptr a5
                    mov al, bl
                    cmp dword ptr d, 0
                    jge A_41759f
                    sub edi, ecx
                A_41759f:
                    inc ecx
                    mov edx, ecx
                    cmp ecx, 4
                    jl A_4175c3
                    shr ecx, 2
                    and edx, 3
                    shl eax, 8
                    mov al, bl
                    shl eax, 8
                    mov al, bl
                    shl eax, 8
                    mov al, bl
                A_4175c0:
                    stosd
                    loop A_4175c0
                A_4175c3:
                    cmp edx, 0
                    je A_4175d1
                    mov ecx, edx
                A_4175ce:
                    stosb
                    loop A_4175ce
                A_4175d1:
                    popf
            }
        }
        return;
    }
    if (!b) {
        __asm {
                mov esi, dword ptr p
                mov al, byte ptr a5
                mov ecx, dword ptr e
                inc ecx
                mov ebx, dword ptr f
            A_4175ef:
                mov byte ptr [esi], al
                add esi, ebx
                loop A_4175ef
        }
        return;
    }
    if (e < b) {
        a = -b;
        g = e * 2;
        c = b * 2;
        __asm {
                mov esi, dword ptr p
                mov al, byte ptr a5
                mov ecx, dword ptr b
                inc ecx
                mov ebx, dword ptr d
                mov edx, dword ptr a
                mov edi, dword ptr g
            A_417631:
                mov byte ptr [esi], al
                add esi, ebx
                add edx, edi
                cmp edx, 0
                jl A_417646
                add esi, dword ptr f
                sub edx, dword ptr c
            A_417646:
                loop A_417631
        }
        return;
    }
    a = -e;
    g = b * 2;
    c = e * 2;
    __asm {
            mov esi, dword ptr p
            mov al, byte ptr a5
            mov ecx, dword ptr e
            inc ecx
            mov ebx, dword ptr f
            mov edx, dword ptr a
            mov edi, dword ptr g
        A_417678:
            mov byte ptr [esi], al
            add esi, ebx
            add edx, edi
            cmp edx, 0
            jl A_41768d
            add esi, dword ptr d
            sub edx, dword ptr c
        A_41768d:
            loop A_417678
    }
}
