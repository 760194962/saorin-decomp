// SYMBOL 0x414F73 sub_414f73
// SYMBOL 0x45AA84 g_45aa84
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4
// SYMBOL 0x45B880 g_45b880

int sub_414f73();
extern int g_45aa84;
extern int g_45b880;
extern int g_45abc4;
extern int g_45aba8;

// FUNCTION 0x4147E4
int sub_4147e4(int a1, int a2, int a3, int a4, int a5, int a6, unsigned char a7, unsigned char a8, int a9)
{
    int u;
    int n;
    int r;
    unsigned char b;
    int v;
    int g;
    int f;
    int P;
    int s;
    int t;
    int p;
    int k;
    int c;
    int h;
    int q;
    int l;
    int e;
    int j;
    int i;
    int o;
    int d;
    int a;
    int m;

    if (!a5) {
        return 1;
    }
    if (!a6) {
        return 1;
    }
    u = *(unsigned short *)a5;
    a5 += 2;
    m = *(unsigned short *)a5;
    a5 += 2;
    a = 0;
    t = 0;
    p = g_45aba8 - 1;
    s = g_45abc4 - 1;
    u <<= 4;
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
    if (a1 >= u) {
        return 1;
    }
    if ((a2 -= a4) < 0) {
        a4 = -a2;
        if (a4 >= t) {
            a2 = 0;
        } else {
            a2 += t - a4;
            a4 = t;
        }
    } else {
        a2 += t;
        a4 = t;
    }
    if (a4 > s) {
        return 1;
    }
    if (a2 >= m) {
        return 1;
    }
    q = p + 1 - a3;
    c = u - a1;
    if (q > c) {
        q = c;
    }
    v = a1 & 15;
    a1 >>= 4;
    o = 16 - v;
    if (o <= q) {
        c = q - o;
        f = c & 15;
        j = 16 - f;
        h = (c >> 4) + 1;
        if (f > 0) {
            h++;
        } else {
            f = 16;
            j = 0;
        }
    } else {
        o = q;
        f = 0;
        j = v + o;
        h = 1;
    }
    e = s + 1 - a4;
    c = m - a2;
    if (e > c) {
        e = c;
    }
    g = a2 & 15;
    a2 >>= 4;
    i = 16 - g;
    if (i <= e) {
        c = e - i;
        l = c & 15;
        n = 16 - l;
        k = (c >> 4) + 1;
        if (l > 0) {
            k++;
        } else {
            l = 16;
            n = 0;
        }
    } else {
        i = e;
        l = 0;
        n = g + i;
        k = 1;
    }
    P = g_45aa84;
    P += g_45aba8 * a4 + a3;
    u >>= 4;
    m >>= 4;
    a5 += (a2 * u + a1) * 2;
    __asm {
            mov ebx, dword ptr a5
            mov edi, dword ptr P
            mov ecx, dword ptr k
            mov edx, dword ptr g_45aba8
    }
    d = 1;
    __asm {
        A_414afb:
            push ecx
            push ebx
            push edi
            mov ecx, dword ptr h
            mov dword ptr r, 1
        A_414b08:
            push ecx
            push edi
            push ebx
            xor eax, eax
            mov ax, word ptr [ebx]
            cmp dword ptr a9, 0
            je A_414b33
            cmp dword ptr a9, 1
            je A_414b4c
            cmp dword ptr a9, 2
            je A_414b65
            jmp A_414ed6
        A_414b33:
            and eax, 0xf000
            cmp eax, 0
            je A_414ed6
            shr eax, 0xc
            mov byte ptr b, al
            jmp A_414b76
        A_414b4c:
            and eax, 0xf000
            cmp eax, 0
            je A_414ed6
            shr eax, 0xc
            mov byte ptr b, al
            jmp A_414b76
        A_414b65:
            and eax, 0xff
            cmp eax, 0
            je A_414ed6
            mov byte ptr b, al
        A_414b76:
            mov esi, dword ptr a6
            mov ebx, offset g_45b880
            xor eax, eax
            mov ah, byte ptr a7
            mov ecx, 0x10
        A_414b88:
            push ecx
            mov ecx, 0x10
        A_414b8e:
            cmp byte ptr [esi], al
            je A_414b9d
            mov byte ptr [ebx], ah
            jmp A_414b9f
        A_414b9d:
            mov byte ptr [ebx], al
        A_414b9f:
            inc esi
            inc ebx
            loop A_414b8e
            pop ecx
            loop A_414b88
            push edx
            xor eax, eax
            mov al, byte ptr a8
            push eax
            mov eax, offset g_45b880
            push eax
            xor eax, eax
            mov al, byte ptr b
            push eax
            call sub_414f73
            add esp, 0xc
            pop edx
            mov esi, offset g_45b880
            cmp dword ptr d, 0
            je A_414c0d
            cmp dword ptr d, 1
            je A_414bea
            cmp dword ptr d, 2
            je A_414c30
            jmp A_414ed6
        A_414bea:
            cmp dword ptr r, 0
            je A_414c8f
            cmp dword ptr r, 1
            je A_414c53
            cmp dword ptr r, 2
            je A_414cbd
            jmp A_414ed6
        A_414c0d:
            cmp dword ptr r, 0
            je A_414d22
            cmp dword ptr r, 1
            je A_414cec
            cmp dword ptr r, 2
            je A_414e2c
            jmp A_414ed6
        A_414c30:
            cmp dword ptr r, 0
            je A_414e89
            cmp dword ptr r, 1
            je A_414e55
            cmp dword ptr r, 2
            je A_414eaf
            jmp A_414ed6
        A_414c53:
            mov ecx, dword ptr i
            mov eax, dword ptr g
            shl eax, 4
            add esi, eax
        A_414c5e:
            push ecx
            push edi
            mov ecx, dword ptr o
            add esi, dword ptr v
        A_414c66:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414c73
            mov byte ptr ds:[edi], al
        A_414c73:
            inc esi
            inc edi
            loop A_414c66
            mov eax, 0x10
            sub eax, dword ptr o
            sub eax, dword ptr v
            add esi, eax
            pop edi
            pop ecx
            add edi, edx
            loop A_414c5e
            jmp A_414ed6
        A_414c8f:
            mov ecx, dword ptr i
            mov eax, dword ptr g
            shl eax, 4
            add esi, eax
        A_414c9a:
            push ecx
            push edi
            mov ecx, 0x10
        A_414ca1:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414cae
            mov byte ptr ds:[edi], al
        A_414cae:
            inc esi
            inc edi
            loop A_414ca1
            pop edi
            pop ecx
            add edi, edx
            loop A_414c9a
            jmp A_414ed6
        A_414cbd:
            mov ecx, dword ptr i
            mov eax, dword ptr g
            shl eax, 4
            add esi, eax
        A_414cc8:
            push ecx
            push edi
            mov ecx, dword ptr f
        A_414ccd:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414cda
            mov byte ptr ds:[edi], al
        A_414cda:
            inc esi
            inc edi
            loop A_414ccd
            add esi, dword ptr j
            pop edi
            pop ecx
            add edi, edx
            loop A_414cc8
            jmp A_414ed6
        A_414cec:
            mov ecx, 0x10
        A_414cf1:
            push ecx
            push edi
            mov ecx, dword ptr o
            add esi, dword ptr v
        A_414cf9:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414d06
            mov byte ptr ds:[edi], al
        A_414d06:
            inc esi
            inc edi
            loop A_414cf9
            mov eax, 0x10
            sub eax, dword ptr o
            sub eax, dword ptr v
            add esi, eax
            pop edi
            pop ecx
            add edi, edx
            loop A_414cf1
            jmp A_414ed6
        A_414d22:
            mov ecx, 0x10
        A_414d27:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414d34
            mov byte ptr ds:[edi], al
        A_414d34:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414d43
            mov byte ptr ds:[edi], al
        A_414d43:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414d52
            mov byte ptr ds:[edi], al
        A_414d52:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414d61
            mov byte ptr ds:[edi], al
        A_414d61:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414d70
            mov byte ptr ds:[edi], al
        A_414d70:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414d7f
            mov byte ptr ds:[edi], al
        A_414d7f:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414d8e
            mov byte ptr ds:[edi], al
        A_414d8e:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414d9d
            mov byte ptr ds:[edi], al
        A_414d9d:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414dac
            mov byte ptr ds:[edi], al
        A_414dac:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414dbb
            mov byte ptr ds:[edi], al
        A_414dbb:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414dca
            mov byte ptr ds:[edi], al
        A_414dca:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414dd9
            mov byte ptr ds:[edi], al
        A_414dd9:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414de8
            mov byte ptr ds:[edi], al
        A_414de8:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414df7
            mov byte ptr ds:[edi], al
        A_414df7:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414e06
            mov byte ptr ds:[edi], al
        A_414e06:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414e15
            mov byte ptr ds:[edi], al
        A_414e15:
            inc esi
            sub edi, 0xf
            add edi, edx
            loop A_414e22
            jmp A_414e27
        A_414e22:
            jmp A_414d27
        A_414e27:
            jmp A_414ed6
        A_414e2c:
            mov ecx, 0x10
        A_414e31:
            push ecx
            push edi
            mov ecx, dword ptr f
        A_414e36:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414e43
            mov byte ptr ds:[edi], al
        A_414e43:
            inc esi
            inc edi
            loop A_414e36
            add esi, dword ptr j
            pop edi
            pop ecx
            add edi, edx
            loop A_414e31
            jmp A_414ed6
        A_414e55:
            mov ecx, dword ptr l
        A_414e58:
            push ecx
            push edi
            mov ecx, dword ptr o
            add esi, dword ptr v
        A_414e60:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414e6d
            mov byte ptr ds:[edi], al
        A_414e6d:
            inc esi
            inc edi
            loop A_414e60
            mov eax, 0x10
            sub eax, dword ptr o
            sub eax, dword ptr v
            add esi, eax
            pop edi
            pop ecx
            add edi, edx
            loop A_414e58
            jmp A_414ed6
        A_414e89:
            mov ecx, dword ptr l
        A_414e8c:
            push ecx
            push edi
            mov ecx, 0x10
        A_414e93:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414ea0
            mov byte ptr ds:[edi], al
        A_414ea0:
            inc esi
            inc edi
            loop A_414e93
            pop edi
            pop ecx
            add edi, edx
            loop A_414e8c
            jmp A_414ed6
        A_414eaf:
            mov ecx, dword ptr l
        A_414eb2:
            push ecx
            push edi
            mov ecx, dword ptr f
        A_414eb7:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414ec4
            mov byte ptr ds:[edi], al
        A_414ec4:
            inc esi
            inc edi
            loop A_414eb7
            add esi, dword ptr j
            pop edi
            pop ecx
            add edi, edx
            loop A_414eb2
            jmp A_414ed6
        A_414ed6:
            pop ebx
            pop edi
            pop ecx
            cmp dword ptr r, 1
            je A_414eeb
            add edi, 0x10
            jmp A_414eee
        A_414eeb:
            add edi, dword ptr o
        A_414eee:
            add ebx, 2
            loop A_414ef8
            jmp A_414f14
        A_414ef8:
            mov dword ptr r, 0
            cmp ecx, 1
            jne A_414f0f
            mov dword ptr r, 2
        A_414f0f:
            jmp A_414b08
        A_414f14:
            pop edi
            cmp dword ptr d, 1
            je A_414f2e
            mov eax, dword ptr g_45aba8
            shl eax, 4
            add edi, eax
            jmp A_414f3a
        A_414f2e:
            mov eax, dword ptr g_45aba8
            mov ecx, dword ptr i
        A_414f36:
            add edi, eax
            loop A_414f36
        A_414f3a:
            pop ebx
            mov eax, dword ptr u
            shl eax, 1
            add ebx, eax
            pop ecx
            loop A_414f4b
            jmp A_414f67
        A_414f4b:
            mov dword ptr d, 0
            cmp ecx, 1
            jne A_414f62
            mov dword ptr d, 2
        A_414f62:
            jmp A_414afb
        A_414f67:
    }
    return 0;
}
