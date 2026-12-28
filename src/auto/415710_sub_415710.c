#include <windows.h>

// SYMBOL 0x45AA84 g_45aa84
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4
extern int pad0, pad1, pad2, pad3, pad4, pad5, pad6, pad7, pad8, pad9, pad10, pad11, pad12, pad13, pad14, pad15, pad16, pad17, pad18, pad19, pad20, pad21, pad22, pad23, pad24, pad25, pad26, pad27, pad28, pad29, pad30, pad31, pad32, pad33, pad34, pad35, pad36, pad37, pad38, pad39, pad40, pad41, pad42, pad43, pad44, pad45, pad46;     // moves the symbols that follow in the compiler's memory
extern int g_45aba8;
extern int g_45aa84;
extern int g_45abc4;

// FUNCTION 0x415710
int sub_415710(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
    int P;
    int s;
    int K;
    int q;
    int t;
    int L;
    int p;
    int a;
    int c;
    int d;
    int z;
    int r;
    int u;
    int j;
    int e;
    int v;
    int w;
    int b;
    int k;
    int g;
    int f;
    int y;
    int l;
    int m;
    int n;
    int o;
    int x;
    int i;
    int h;

    if (!a5) {
        return 1;
    }
    if (!a6) {
        return 1;
    }
    if (a8 == 1) {
        m = 0;
        g = 16;
    } else if (a8 == 2) {
        m = 1;
        g = 8;
    } else if (a8 == 4) {
        m = 3;
        g = 4;
    } else if (a8 == 8) {
        m = 7;
        g = 2;
    } else if (a8 == 16) {
        m = 15;
        g = 1;
    } else {
        return 1;
    }
    i = *(unsigned short *)a6;
    a6 += 2;
    w = *(unsigned short *)a5;
    a5 += 2;
    L = *(unsigned short *)a5;
    a5 += 2;
    q = 0;
    f = 0;
    P = g_45aba8 - 1;
    t = g_45abc4 - 1;
    w <<= 4;
    L <<= 4;
    if ((a1 -= a3) < 0) {
        a3 = -a1;
        if (q <= a3) {
            a1 = 0;
        } else {
            a1 += q - a3;
            a3 = q;
        }
    } else {
        a1 += q;
        a3 = q;
    }
    if (P < a3) {
        return 1;
    }
    if (w <= a1) {
        return 1;
    }
    if ((a2 -= a4) < 0) {
        a4 = -a2;
        if (f <= a4) {
            a2 = 0;
        } else {
            a2 += f - a4;
            a4 = f;
        }
    } else {
        a2 += f;
        a4 = f;
    }
    if (t < a4) {
        return 1;
    }
    if (L <= a2) {
        return 1;
    }
    b = P + 1 - a3;
    b = b * a8;
    d = w - a1;
    if (b > d) {
        b = d;
    }
    x = a1 & 15;
    a1 >>= 4;
    o = 16 - x;
    if (b >= o) {
        d = b - o;
        h = d & 15;
        k = 16 - h;
        j = (d >> 4) + 1;
        if (h > 0) {
            j++;
        } else {
            h = 16;
            k = 0;
        }
    } else {
        o = b;
        h = 0;
        k = x + o;
        j = 1;
    }
    v = t + 1 - a4;
    v = v * a8;
    d = L - a2;
    if (v > d) {
        v = d;
    }
    y = a2 & 15;
    a2 >>= 4;
    z = 16 - y;
    if (v >= z) {
        d = v - z;
        l = d & 15;
        n = 16 - l;
        K = (d >> 4) + 1;
        if (l > 0) {
            K++;
        } else {
            l = 16;
            n = 0;
        }
    } else {
        z = v;
        l = 0;
        n = y + z;
        K = 1;
    }
    a = g_45aa84;
    a += g_45aba8 * a4 + a3;
    w >>= 4;
    L >>= 4;
    a5 += (w * a2 + a1) * 2;
    __asm {
            mov ebx, dword ptr a5
            mov edi, dword ptr a
            mov ecx, dword ptr K
            mov edx, dword ptr g_45aba8
    }
    u = 1;
    __asm {
        A_415ae5:
            push ecx
            push ebx
            push edi
            mov ecx, dword ptr j
            mov dword ptr s, 1
        A_415af2:
            push ecx
            push edi
            push ebx
            xor eax, eax
            mov ax, word ptr [ebx]
            and eax, 0x3ff
            cmp eax, 0
            je A_415c20
            cmp eax, dword ptr i
            jg A_415c20
            cmp dword ptr a7, 0
            je A_415b28
            shl eax, 1
            mov ebx, dword ptr a7
            add ebx, eax
            xor eax, eax
            mov ax, word ptr [ebx]
        A_415b28:
            dec eax
            shl eax, 8
            mov esi, dword ptr a6
            add esi, eax
            mov dword ptr c, 0
            mov dword ptr e, 0
            cmp dword ptr u, 0
            je A_415b75
            cmp dword ptr u, 2
            je A_415b66
            mov ecx, dword ptr z
            mov eax, dword ptr y
            mov dword ptr r, eax
            shl eax, 4
            add esi, eax
            jmp A_415b81
        A_415b66:
            mov ecx, dword ptr l
            mov dword ptr r, 0
            jmp A_415b81
        A_415b75:
            mov ecx, 0x10
            mov dword ptr r, 0
        A_415b81:
            mov eax, dword ptr r
            and eax, dword ptr m
            jne A_415c0e
            inc dword ptr e
            mov dword ptr c, 0
            push ecx
            push edi
            push esi
            cmp dword ptr s, 0
            je A_415bcd
            cmp dword ptr s, 2
            je A_415bbe
            mov ecx, dword ptr o
            mov eax, dword ptr x
            add esi, eax
            mov dword ptr p, eax
            jmp A_415bd9
        A_415bbe:
            mov ecx, dword ptr h
            mov dword ptr p, 0
            jmp A_415bd9
        A_415bcd:
            mov ecx, 0x10
            mov dword ptr p, 0
        A_415bd9:
            mov eax, dword ptr p
            and eax, dword ptr m
            jne A_415bf6
            inc dword ptr c
            mov al, byte ptr [esi]
            cmp al, 0
            je A_415bf5
            mov byte ptr ds:[edi], al
        A_415bf5:
            inc edi
        A_415bf6:
            inc esi
            inc dword ptr p
            loop A_415bd9
            pop esi
            add esi, 0x10
            pop edi
            add edi, edx
            inc dword ptr r
            pop ecx
            loop A_415c1b
            jmp A_415d0f
        A_415c0e:
            add esi, 0x10
            inc dword ptr r
            loop A_415c1b
            jmp A_415d0f
        A_415c1b:
            jmp A_415b81
        A_415c20:
            cmp dword ptr u, 0
            jne A_415c42
            cmp dword ptr s, 0
            jne A_415c42
            mov eax, dword ptr g
            mov dword ptr e, eax
            mov dword ptr c, eax
            jmp A_415d0f
        A_415c42:
            mov dword ptr c, 0
            mov dword ptr e, 0
            cmp dword ptr u, 0
            je A_415c81
            cmp dword ptr u, 2
            je A_415c72
            mov ecx, dword ptr z
            mov eax, dword ptr y
            mov dword ptr r, eax
            jmp A_415c8d
        A_415c72:
            mov ecx, dword ptr l
            mov dword ptr r, 0
            jmp A_415c8d
        A_415c81:
            mov ecx, 0x10
            mov dword ptr r, 0
        A_415c8d:
            mov eax, dword ptr r
            and eax, dword ptr m
            jne A_415d00
            inc dword ptr e
            mov dword ptr c, 0
            push ecx
            cmp dword ptr s, 0
            je A_415cd5
            cmp dword ptr s, 2
            je A_415cc6
            mov ecx, dword ptr o
            mov eax, dword ptr x
            mov dword ptr p, eax
            jmp A_415ce1
        A_415cc6:
            mov ecx, dword ptr h
            mov dword ptr p, 0
            jmp A_415ce1
        A_415cd5:
            mov ecx, 0x10
            mov dword ptr p, 0
        A_415ce1:
            mov eax, dword ptr p
            and eax, dword ptr m
            jne A_415cf0
            inc dword ptr c
        A_415cf0:
            inc dword ptr p
            loop A_415ce1
            inc dword ptr r
            pop ecx
            loop A_415d0a
            jmp A_415d0f
        A_415d00:
            inc dword ptr r
            loop A_415d0a
            jmp A_415d0f
        A_415d0a:
            jmp A_415c8d
        A_415d0f:
            pop ebx
            pop edi
            pop ecx
            add edi, dword ptr c
            add ebx, 2
            loop A_415d1f
            jmp A_415d3b
        A_415d1f:
            mov dword ptr s, 0
            cmp ecx, 1
            jne A_415d36
            mov dword ptr s, 2
        A_415d36:
            jmp A_415af2
        A_415d3b:
            pop edi
            mov eax, dword ptr g_45aba8
            mov ecx, dword ptr e
            cmp ecx, 0
            je A_415d51
        A_415d4d:
            add edi, eax
            loop A_415d4d
        A_415d51:
            pop ebx
            mov eax, dword ptr w
            shl eax, 1
            add ebx, eax
            pop ecx
            loop A_415d62
            jmp A_415d7e
        A_415d62:
            mov dword ptr u, 0
            cmp ecx, 1
            jne A_415d79
            mov dword ptr u, 2
        A_415d79:
            jmp A_415ae5
        A_415d7e:
    }
    return 0;
}
