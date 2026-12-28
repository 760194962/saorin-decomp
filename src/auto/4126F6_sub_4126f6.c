// SYMBOL 0x45AA84 g_45aa84
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4
extern int pad0, pad1;     // moves the symbols that follow in the compiler's memory
extern int g_45aba8;
extern int g_45aa84;
extern int g_45abc4;

// FUNCTION 0x4126F6
int sub_4126f6(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    int u;
    int q;
    int t;
    int s;
    int a;
    int o;
    int e;
    int g;
    int v;
    int f;
    int d;
    int c;
    int l;
    int j;
    int P;
    int r;
    int k;
    int n;
    int m;
    int b;
    int p;
    int i;
    int h;

    if (!a5) {
        return 1;
    }
    if (!a6) {
        return 1;
    }
    v = *(unsigned short *)a6;
    a6 += 2;
    e = *(unsigned short *)a5;
    a5 += 2;
    m = *(unsigned short *)a5;
    a5 += 2;
    a = 0;
    d = 0;
    p = g_45aba8 - 1;
    c = g_45abc4 - 1;
    e <<= 4;
    m <<= 4;
    if ((a1 -= a3) < 0) {
        a3 = -a1;
        if (a3 >= a) {
            a1 = 0;
        } else {
            a1 += a - a3;
            a3 = a;
        }
    } else {
        a1 += a;
        a3 = a;
    }
    if (a3 > p) {
        return 1;
    }
    if (a1 >= e) {
        return 1;
    }
    if ((a2 -= a4) < 0) {
        a4 = -a2;
        if (a4 >= d) {
            a2 = 0;
        } else {
            a2 += d - a4;
            a4 = d;
        }
    } else {
        a2 += d;
        a4 = d;
    }
    if (a4 > c) {
        return 1;
    }
    if (a2 >= m) {
        return 1;
    }
    q = p + 1 - a3;
    r = e - a1;
    if (q > r) {
        q = r;
    }
    f = a1 & 15;
    a1 >>= 4;
    o = 16 - f;
    if (o <= q) {
        r = q - o;
        u = r & 15;
        j = 16 - u;
        h = (r >> 4) + 1;
        if (u > 0) {
            h++;
        } else {
            u = 16;
            j = 0;
        }
    } else {
        o = q;
        u = 0;
        j = f + o;
        h = 1;
    }
    t = c + 1 - a4;
    r = m - a2;
    if (t > r) {
        t = r;
    }
    g = a2 & 15;
    a2 >>= 4;
    i = 16 - g;
    if (i <= t) {
        r = t - i;
        l = r & 15;
        n = 16 - l;
        k = (r >> 4) + 1;
        if (l > 0) {
            k++;
        } else {
            l = 16;
            n = 0;
        }
    } else {
        i = t;
        l = 0;
        n = g + i;
        k = 1;
    }
    P = g_45aa84;
    P += g_45aba8 * a4 + a3;
    e >>= 4;
    m >>= 4;
    a5 += (a2 * e + a1) * 2;
    __asm {
            mov ebx, dword ptr a5
            mov edi, dword ptr P
            mov ecx, dword ptr k
            mov edx, dword ptr g_45aba8
    }
    s = 1;
    __asm {
        A_412a1c:
            push ecx
            push ebx
            push edi
            mov ecx, dword ptr h
            mov dword ptr b, 1
        A_412a29:
            push ecx
            push edi
            push ebx
            xor eax, eax
            mov ax, word ptr [ebx]
            and eax, 0x3ff
            cmp eax, 0
            je A_412c6f
            cmp eax, dword ptr v
            jg A_412c6f
            cmp dword ptr a7, 0
            je A_412a5f
            shl eax, 1
            mov ebx, dword ptr a7
            add ebx, eax
            xor eax, eax
            mov ax, word ptr [ebx]
        A_412a5f:
            dec eax
            shl eax, 8
            mov esi, dword ptr a6
            add esi, eax
            cmp dword ptr s, 0
            je A_412aae
            cmp dword ptr s, 1
            je A_412a8b
            cmp dword ptr s, 2
            je A_412ad1
            jmp A_412c6f
        A_412a8b:
            cmp dword ptr b, 0
            je A_412b28
            cmp dword ptr b, 1
            je A_412af4
            cmp dword ptr b, 2
            je A_412b52
            jmp A_412c6f
        A_412aae:
            cmp dword ptr b, 0
            je A_412ba7
            cmp dword ptr b, 1
            je A_412b79
            cmp dword ptr b, 2
            je A_412be1
            jmp A_412c6f
        A_412ad1:
            cmp dword ptr b, 0
            je A_412c2e
            cmp dword ptr b, 1
            je A_412c02
            cmp dword ptr b, 2
            je A_412c50
            jmp A_412c6f
        A_412af4:
            mov ecx, dword ptr i
            mov eax, dword ptr g
            shl eax, 4
            add esi, eax
        A_412aff:
            push ecx
            push edi
            mov ecx, dword ptr o
            add esi, dword ptr f
        A_412b07:
            mov al, byte ptr [esi]
            mov byte ptr ds:[edi], al
            inc esi
            inc edi
            loop A_412b07
            mov eax, 0x10
            sub eax, dword ptr o
            sub eax, dword ptr f
            add esi, eax
            pop edi
            pop ecx
            add edi, edx
            loop A_412aff
            jmp A_412c6f
        A_412b28:
            mov ecx, dword ptr i
            mov eax, dword ptr g
            shl eax, 4
            add esi, eax
        A_412b33:
            push ecx
            push edi
            mov ecx, 4
        A_412b3a:
            mov eax, dword ptr [esi]
            mov dword ptr ds:[edi], eax
            add esi, 4
            add edi, 4
            loop A_412b3a
            pop edi
            pop ecx
            add edi, edx
            loop A_412b33
            jmp A_412c6f
        A_412b52:
            mov ecx, dword ptr i
            mov eax, dword ptr g
            shl eax, 4
            add esi, eax
        A_412b5d:
            push ecx
            push edi
            mov ecx, dword ptr u
        A_412b62:
            mov al, byte ptr [esi]
            mov byte ptr ds:[edi], al
            inc esi
            inc edi
            loop A_412b62
            add esi, dword ptr j
            pop edi
            pop ecx
            add edi, edx
            loop A_412b5d
            jmp A_412c6f
        A_412b79:
            mov ecx, 0x10
        A_412b7e:
            push ecx
            push edi
            mov ecx, dword ptr o
            add esi, dword ptr f
        A_412b86:
            mov al, byte ptr [esi]
            mov byte ptr ds:[edi], al
            inc esi
            inc edi
            loop A_412b86
            mov eax, 0x10
            sub eax, dword ptr o
            sub eax, dword ptr f
            add esi, eax
            pop edi
            pop ecx
            add edi, edx
            loop A_412b7e
            jmp A_412c6f
        A_412ba7:
            mov ecx, 0x10
        A_412bac:
            mov eax, dword ptr [esi]
            mov dword ptr ds:[edi], eax
            add esi, 4
            add edi, 4
            mov eax, dword ptr [esi]
            mov dword ptr ds:[edi], eax
            add esi, 4
            add edi, 4
            mov eax, dword ptr [esi]
            mov dword ptr ds:[edi], eax
            add esi, 4
            add edi, 4
            mov eax, dword ptr [esi]
            mov dword ptr ds:[edi], eax
            add esi, 4
            sub edi, 0xc
            add edi, edx
            loop A_412bac
            jmp A_412c6f
        A_412be1:
            mov ecx, 0x10
        A_412be6:
            push ecx
            push edi
            mov ecx, dword ptr u
        A_412beb:
            mov al, byte ptr [esi]
            mov byte ptr ds:[edi], al
            inc esi
            inc edi
            loop A_412beb
            add esi, dword ptr j
            pop edi
            pop ecx
            add edi, edx
            loop A_412be6
            jmp A_412c6f
        A_412c02:
            mov ecx, dword ptr l
        A_412c05:
            push ecx
            push edi
            mov ecx, dword ptr o
            add esi, dword ptr f
        A_412c0d:
            mov al, byte ptr [esi]
            mov byte ptr ds:[edi], al
            inc esi
            inc edi
            loop A_412c0d
            mov eax, 0x10
            sub eax, dword ptr o
            sub eax, dword ptr f
            add esi, eax
            pop edi
            pop ecx
            add edi, edx
            loop A_412c05
            jmp A_412c6f
        A_412c2e:
            mov ecx, dword ptr l
        A_412c31:
            push ecx
            push edi
            mov ecx, 4
        A_412c38:
            mov eax, dword ptr [esi]
            mov dword ptr ds:[edi], eax
            add esi, 4
            add edi, 4
            loop A_412c38
            pop edi
            pop ecx
            add edi, edx
            loop A_412c31
            jmp A_412c6f
        A_412c50:
            mov ecx, dword ptr l
        A_412c53:
            push ecx
            push edi
            mov ecx, dword ptr u
        A_412c58:
            mov al, byte ptr [esi]
            mov byte ptr ds:[edi], al
            inc esi
            inc edi
            loop A_412c58
            add esi, dword ptr j
            pop edi
            pop ecx
            add edi, edx
            loop A_412c53
            jmp A_412c6f
        A_412c6f:
            pop ebx
            pop edi
            pop ecx
            cmp dword ptr b, 1
            je A_412c84
            add edi, 0x10
            jmp A_412c87
        A_412c84:
            add edi, dword ptr o
        A_412c87:
            add ebx, 2
            loop A_412c91
            jmp A_412cad
        A_412c91:
            mov dword ptr b, 0
            cmp ecx, 1
            jne A_412ca8
            mov dword ptr b, 2
        A_412ca8:
            jmp A_412a29
        A_412cad:
            pop edi
            cmp dword ptr s, 1
            je A_412cc7
            mov eax, dword ptr g_45aba8
            shl eax, 4
            add edi, eax
            jmp A_412cd3
        A_412cc7:
            mov eax, dword ptr g_45aba8
            mov ecx, dword ptr i
        A_412ccf:
            add edi, eax
            loop A_412ccf
        A_412cd3:
            pop ebx
            mov eax, dword ptr e
            shl eax, 1
            add ebx, eax
            pop ecx
            loop A_412ce4
            jmp A_412d00
        A_412ce4:
            mov dword ptr s, 0
            cmp ecx, 1
            jne A_412cfb
            mov dword ptr s, 2
        A_412cfb:
            jmp A_412a1c
        A_412d00:
    }
    return 0;
}
