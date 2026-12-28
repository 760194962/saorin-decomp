#include <windows.h>

// SYMBOL 0x45AA84 g_45aa84
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4

extern int pad0, pad1, pad2, pad3, pad4, pad5, pad6, pad7, pad8, pad9, pad10, pad11;     // moves the symbols that follow in the compiler's memory
extern int g_45aa84;
extern int g_45aba8;
extern int g_45abc4;

// FUNCTION 0x423CC2
int sub_423cc2(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11)
{
    int f;
    int p;
    int a;
    int b;
    int c;
    int e;
    char g;
    char h;
    int i;
    int j;
    int d;
    int k;

    if (a2 <= 0) {
        return 1;
    }
    if (a3 <= 0) {
        return 1;
    }
    a6 -= a4;
    a4 = 0;
    a7 -= a5;
    a5 = 0;
    if (g_45aba8 <= a6) {
        return 1;
    }
    if (g_45abc4 <= a7) {
        return 1;
    }
    if (a6 < 0) {
        e = -a6;
        i = a2 - e;
        if (i <= 0) {
            return 1;
        }
        a = 0;
    } else {
        e = 0;
        i = a2;
        a = a6;
    }
    d = g_45aba8 - a;
    if (d < i) {
        i = d;
    }
    if (a7 < 0) {
        f = -a7;
        j = a3 - f;
        if (j <= 0) {
            return 1;
        }
        c = 0;
    } else {
        f = 0;
        j = a3;
        c = a7;
    }
    d = g_45abc4 - c;
    if (d < j) {
        j = d;
    }
    a1 += f * a2 + e;
    b = g_45aa84;
    b += g_45aba8 * c + a;
    if (!a8 && ((!a9 || a10 == -1) && a11 == -1)) {
        __asm {
                mov ebx, dword ptr b
                mov esi, dword ptr a1
                mov ecx, dword ptr j
            A_423e72:
                push ecx
                mov edx, ebx
                mov edi, esi
                mov ecx, dword ptr i
                shr ecx, 2
                cmp ecx, 0
                je A_423e92
            A_423e86:
                mov eax, dword ptr [esi]
                mov dword ptr [ebx], eax
                add esi, 4
                add ebx, 4
                loop A_423e86
            A_423e92:
                mov ecx, dword ptr i
                and ecx, 3
                cmp ecx, 0
                je A_423ea9
            A_423ea1:
                mov al, byte ptr [esi]
                mov byte ptr [ebx], al
                inc esi
                inc ebx
                loop A_423ea1
            A_423ea9:
                mov ebx, edx
                mov esi, edi
                add ebx, dword ptr g_45aba8
                add esi, dword ptr a2
                pop ecx
                loop A_423e72
        }
        return;
    }
    if (a8 == 1 && ((!a9 || a10 == -1) && a11 == -1)) {
        __asm {
                mov ebx, dword ptr b
                mov esi, dword ptr a1
                mov ecx, dword ptr j
            A_423eef:
                push ecx
                mov edx, ebx
                mov edi, esi
                mov ecx, dword ptr i
            A_423ef7:
                mov al, byte ptr [esi]
                cmp al, 0
                je A_423f03
                mov byte ptr [ebx], al
            A_423f03:
                inc esi
                inc ebx
                loop A_423ef7
                mov ebx, edx
                mov esi, edi
                add ebx, dword ptr g_45aba8
                add esi, dword ptr a2
                pop ecx
                loop A_423eef
        }
        return;
    }
    if (!a8 && ((!a9 || a10 == -1) && a11 > 0)) {
        __asm {
                mov ebx, dword ptr b
                mov esi, dword ptr a1
                mov eax, dword ptr a11
                shl eax, 8
                and eax, dword ptr a11
                shl eax, 8
                and eax, dword ptr a11
                shl eax, 8
                and eax, dword ptr a11
                mov ecx, dword ptr j
            A_423f62:
                push ecx
                mov edx, ebx
                mov ecx, dword ptr i
                shr ecx, 2
                cmp ecx, 0
                je A_423f7b
            A_423f74:
                mov dword ptr [ebx], eax
                add ebx, 4
                loop A_423f74
            A_423f7b:
                mov ecx, dword ptr i
                and ecx, 3
                cmp ecx, 0
                je A_423f8f
            A_423f8a:
                mov byte ptr [ebx], al
                inc ebx
                loop A_423f8a
            A_423f8f:
                mov ebx, edx
                add ebx, dword ptr g_45aba8
                pop ecx
                loop A_423f62
        }
        return;
    }
    if (a8 == 1 && ((!a9 || a10 == -1) && a11 > 0)) {
        g = *(char *)&a11;
        __asm {
                mov ebx, dword ptr b
                mov esi, dword ptr a1
                mov ah, byte ptr g
                mov ecx, dword ptr j
            A_423fd9:
                push ecx
                mov edx, ebx
                mov edi, esi
                mov ecx, dword ptr i
            A_423fe1:
                mov al, byte ptr [esi]
                cmp al, 0
                je A_423fed
                mov byte ptr [ebx], ah
            A_423fed:
                inc esi
                inc ebx
                loop A_423fe1
                mov ebx, edx
                mov esi, edi
                add ebx, dword ptr g_45aba8
                add esi, dword ptr a2
                pop ecx
                loop A_423fd9
        }
        return;
    }
    if (!a8 && (a9 && (a10 != -1 && a11 == -1))) {
        h = *(char *)&a10;
        k = a & 15;
        p = c & 15;
        __asm {
                mov ebx, dword ptr b
                mov esi, dword ptr a1
                mov ah, byte ptr h
                mov ecx, dword ptr j
            A_424052:
                push ecx
                push ebx
                push esi
                mov edi, dword ptr a9
                mov edx, dword ptr k
                mov ecx, dword ptr p
                cmp ecx, 0
                je A_42406c
            A_424067:
                add edi, 0x10
                loop A_424067
            A_42406c:
                mov ecx, dword ptr i
            A_42406f:
                push edi
                add edi, edx
                mov al, byte ptr [edi]
                cmp al, 0
                je A_424087
                cmp ah, 0
                je A_42408b
                mov byte ptr [ebx], ah
            A_424087:
                mov al, byte ptr [esi]
                mov byte ptr [ebx], al
            A_42408b:
                inc esi
                inc ebx
                inc edx
                and edx, 0xf
                pop edi
                loop A_42406f
                inc dword ptr p
                and dword ptr p, 0xf
                pop esi
                pop ebx
                add ebx, dword ptr g_45aba8
                add esi, dword ptr a2
                pop ecx
                loop A_424052
        }
        return;
    }
    if (a8 == 1 && (a9 && (a10 != -1 && a11 == -1))) {
        h = *(char *)&a10;
        k = a & 15;
        p = c & 15;
        __asm {
                mov ebx, dword ptr b
                mov esi, dword ptr a1
                mov ah, byte ptr h
                mov ecx, dword ptr j
            A_4240fa:
                push ecx
                push ebx
                push esi
                mov edi, dword ptr a9
                mov edx, dword ptr k
                mov ecx, dword ptr p
                cmp ecx, 0
                je A_424114
            A_42410f:
                add edi, 0x10
                loop A_42410f
            A_424114:
                mov ecx, dword ptr i
            A_424117:
                push edi
                add edi, edx
                mov al, byte ptr [edi]
                cmp al, 0
                je A_42412f
                cmp ah, 0
                je A_42413b
                mov byte ptr [ebx], ah
            A_42412f:
                mov al, byte ptr [esi]
                cmp al, 0
                je A_42413b
                mov byte ptr [ebx], al
            A_42413b:
                inc esi
                inc ebx
                inc edx
                and edx, 0xf
                pop edi
                loop A_424117
                inc dword ptr p
                and dword ptr p, 0xf
                pop esi
                pop ebx
                add ebx, dword ptr g_45aba8
                add esi, dword ptr a2
                pop ecx
                loop A_4240fa
        }
        return;
    }
    if (!a8 && (a9 && (a10 != -1 && (a11 != -1 && (a10 || a11))))) {
        h = *(char *)&a10;
        g = *(char *)&a11;
        k = a & 15;
        p = c & 15;
        __asm {
                mov ebx, dword ptr b
                mov esi, dword ptr a1
                mov ah, byte ptr h
                mov ecx, dword ptr j
            A_4241c4:
                push ecx
                push ebx
                push esi
                mov edi, dword ptr a9
                mov edx, dword ptr k
                mov ecx, dword ptr p
                cmp ecx, 0
                je A_4241de
            A_4241d9:
                add edi, 0x10
                loop A_4241d9
            A_4241de:
                mov ecx, dword ptr i
            A_4241e1:
                push edi
                add edi, edx
                mov al, byte ptr [edi]
                cmp al, 0
                je A_4241f9
                cmp ah, 0
                je A_424206
                mov byte ptr [ebx], ah
            A_4241f9:
                mov al, byte ptr g
                cmp al, 0
                je A_424206
                mov byte ptr [ebx], al
            A_424206:
                inc esi
                inc ebx
                inc edx
                and edx, 0xf
                pop edi
                loop A_4241e1
                inc dword ptr p
                and dword ptr p, 0xf
                pop esi
                pop ebx
                add ebx, dword ptr g_45aba8
                add esi, dword ptr a2
                pop ecx
                loop A_4241c4
        }
        return;
    }
    if (!a8 && (a9 && (a10 != -1 && (a11 != -1 && (a10 || a11))))) {
        h = *(char *)&a10;
        g = *(char *)&a11;
        k = a & 15;
        p = c & 15;
        __asm {
                mov ebx, dword ptr b
                mov esi, dword ptr a1
                mov ah, byte ptr h
                mov ecx, dword ptr j
            A_42428f:
                push ecx
                push ebx
                push esi
                mov edi, dword ptr a9
                mov edx, dword ptr k
                mov ecx, dword ptr p
                cmp ecx, 0
                je A_4242a9
            A_4242a4:
                add edi, 0x10
                loop A_4242a4
            A_4242a9:
                mov ecx, dword ptr i
            A_4242ac:
                push edi
                add edi, edx
                mov al, byte ptr [edi]
                cmp al, 0
                je A_4242c4
                cmp ah, 0
                je A_4242db
                mov byte ptr [ebx], ah
            A_4242c4:
                mov al, byte ptr [esi]
                cmp al, 0
                je A_4242db
                mov al, byte ptr g
                cmp al, 0
                je A_4242db
                mov byte ptr [ebx], al
            A_4242db:
                inc esi
                inc ebx
                inc edx
                and edx, 0xf
                pop edi
                loop A_4242ac
                inc dword ptr p
                and dword ptr p, 0xf
                pop esi
                pop ebx
                add ebx, dword ptr g_45aba8
                add esi, dword ptr a2
                pop ecx
                loop A_42428f
        }
    }
}
