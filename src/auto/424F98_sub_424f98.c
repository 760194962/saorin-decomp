#include <windows.h>

// SYMBOL 0x45AA84 g_45aa84
// SYMBOL 0x45ABA0 g_45aba0
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4

extern int pad0, pad1, pad2, pad3, pad4, pad5, pad6, pad7, pad8, pad9, pad10;     // moves the symbols that follow in the compiler's memory
extern unsigned g_45aa84;
extern unsigned g_45aba0;
extern int g_45aba8;
extern int g_45abc4;

// FUNCTION 0x424F98
int sub_424f98(int a1, int a2, int a3)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int g;
    int h;
    int i;

    if ((unsigned)a2 < 0 || ((unsigned)g_45aba8 <= a2 || ((unsigned)a3 < 0 || (unsigned)g_45abc4 <= a3))) {
        return;
    }
    if (!g_45aa84 || !g_45aba0) {
        return;
    }
    i = a2 + 1;
    g = g_45aba8 - a2;
    d = a3 + 1;
    b = g_45abc4 - a3;
    if ((unsigned)a1 >= 100) {
        a1 = 99;
    }
    f = i - (unsigned)(i * a1) / 100;
    e = g - (unsigned)(g * a1) / 100;
    a = d - (unsigned)(d * a1) / 100;
    h = b - (unsigned)(b * a1) / 100;
    p = g_45aba8 * a3 + a2 + g_45aa84;
    c = g_45aba8 * a3 + a2 + g_45aba0;
    __asm {
            mov ecx, dword ptr b
            mov esi, dword ptr c
            mov edi, dword ptr p
            xor edx, edx
        A_4250c1:
            push ecx
            push esi
            push edi
            push edx
            mov edx, dword ptr g
            mov ecx, edx
            xor ebx, ebx
        A_4250cc:
            mov al, byte ptr [esi]
            mov byte ptr [edi], al
            inc edi
            add ebx, dword ptr e
            cmp ebx, edx
            jl A_4250df
            sub ebx, edx
            inc esi
        A_4250df:
            loop A_4250cc
            pop edx
            pop edi
            add edi, dword ptr g_45aba8
            pop esi
            add edx, dword ptr h
            cmp edx, dword ptr b
            jl A_4250ff
            sub edx, dword ptr b
            add esi, dword ptr g_45aba8
        A_4250ff:
            pop ecx
            loop A_4250c1
    }
    __asm {
            mov ecx, dword ptr d
            mov esi, dword ptr c
            mov edi, dword ptr p
            xor edx, edx
        A_42510d:
            push ecx
            push esi
            push edi
            push edx
            mov edx, dword ptr g
            mov ecx, edx
            xor ebx, ebx
        A_425118:
            mov al, byte ptr [esi]
            mov byte ptr [edi], al
            inc edi
            add ebx, dword ptr e
            cmp ebx, edx
            jl A_42512b
            sub ebx, edx
            inc esi
        A_42512b:
            loop A_425118
            pop edx
            pop edi
            sub edi, dword ptr g_45aba8
            pop esi
            add edx, dword ptr a
            cmp edx, dword ptr d
            jl A_42514b
            sub edx, dword ptr d
            sub esi, dword ptr g_45aba8
        A_42514b:
            pop ecx
            loop A_42510d
    }
    __asm {
            mov ecx, dword ptr b
            mov esi, dword ptr c
            mov edi, dword ptr p
            xor edx, edx
        A_425159:
            push ecx
            push esi
            push edi
            push edx
            mov edx, dword ptr i
            mov ecx, edx
            xor ebx, ebx
        A_425164:
            mov al, byte ptr [esi]
            mov byte ptr [edi], al
            dec edi
            add ebx, dword ptr f
            cmp ebx, edx
            jl A_425177
            sub ebx, edx
            dec esi
        A_425177:
            loop A_425164
            pop edx
            pop edi
            add edi, dword ptr g_45aba8
            pop esi
            add edx, dword ptr h
            cmp edx, dword ptr b
            jl A_425197
            sub edx, dword ptr b
            add esi, dword ptr g_45aba8
        A_425197:
            pop ecx
            loop A_425159
    }
    __asm {
            mov ecx, dword ptr d
            mov esi, dword ptr c
            mov edi, dword ptr p
            xor edx, edx
        A_4251a5:
            push ecx
            push esi
            push edi
            push edx
            mov edx, dword ptr i
            mov ecx, edx
            xor ebx, ebx
        A_4251b0:
            mov al, byte ptr [esi]
            mov byte ptr [edi], al
            dec edi
            add ebx, dword ptr f
            cmp ebx, edx
            jl A_4251c3
            sub ebx, edx
            dec esi
        A_4251c3:
            loop A_4251b0
            pop edx
            pop edi
            sub edi, dword ptr g_45aba8
            pop esi
            add edx, dword ptr a
            cmp edx, dword ptr d
            jl A_4251e3
            sub edx, dword ptr d
            sub esi, dword ptr g_45aba8
        A_4251e3:
            pop ecx
            loop A_4251a5
    }
}
