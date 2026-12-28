// SYMBOL 0x45AA84 g_45aa84
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4
extern int pad0, pad1, pad2;     // moves the symbols that follow in the compiler's memory
extern int g_45aba8;
extern int g_45abc4;
extern int g_45aa84;

// FUNCTION 0x412D0C
int sub_412d0c(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    int t;
    int u;
    int h;
    int P;
    int l;
    int m;
    int r;
    int s;
    int b;
    int c;
    int q;
    int a;
    int p;
    int v;
    int k;
    int j;
    int o;
    int i;
    int d;
    int e;
    int g;
    int f;
    int n;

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
        if (a <= a3) {
            a1 = 0;
        } else {
            a1 += a - a3;
            a3 = a;
        }
    } else {
        a1 += a;
        a3 = a;
    }
    if (p < a3) {
        return 1;
    }
    if (a1 >= e) {
        return 1;
    }
    if ((a2 -= a4) < 0) {
        a4 = -a2;
        if (d <= a4) {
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
    if (r < q) {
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
    if (r < t) {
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
        A_413032:
            push ecx
            push ebx
            push edi
            mov ecx, dword ptr h
            mov dword ptr b, 1
        A_41303f:
            push ecx
            push edi
            push ebx
            xor eax, eax
            mov ax, word ptr [ebx]
            and eax, 0x3ff
            cmp eax, 0
            je A_41338d
            cmp eax, dword ptr v
            jg A_41338d
            cmp dword ptr a7, 0
            je A_413075
            shl eax, 1
            mov ebx, dword ptr a7
            add ebx, eax
            xor eax, eax
            mov ax, word ptr [ebx]
        A_413075:
            dec eax
            shl eax, 8
            mov esi, dword ptr a6
            add esi, eax
            cmp dword ptr s, 0
            je A_4130c4
            cmp dword ptr s, 1
            je A_4130a1
            cmp dword ptr s, 2
            je A_4130e7
            jmp A_41338d
        A_4130a1:
            cmp dword ptr b, 0
            je A_413146
            cmp dword ptr b, 1
            je A_41310a
            cmp dword ptr b, 2
            je A_413174
            jmp A_41338d
        A_4130c4:
            cmp dword ptr b, 0
            je A_4131d9
            cmp dword ptr b, 1
            je A_4131a3
            cmp dword ptr b, 2
            je A_4132e3
            jmp A_41338d
        A_4130e7:
            cmp dword ptr b, 0
            je A_413340
            cmp dword ptr b, 1
            je A_41330c
            cmp dword ptr b, 2
            je A_413366
            jmp A_41338d
        A_41310a:
            mov ecx, dword ptr i
            mov eax, dword ptr g
            shl eax, 4
            add esi, eax
        A_413115:
            push ecx
            push edi
            mov ecx, dword ptr o
            add esi, dword ptr f
        A_41311d:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_41312a
            mov byte ptr ds:[edi], al
        A_41312a:
            inc esi
            inc edi
            loop A_41311d
            mov eax, 0x10
            sub eax, dword ptr o
            sub eax, dword ptr f
            add esi, eax
            pop edi
            pop ecx
            add edi, edx
            loop A_413115
            jmp A_41338d
        A_413146:
            mov ecx, dword ptr i
            mov eax, dword ptr g
            shl eax, 4
            add esi, eax
        A_413151:
            push ecx
            push edi
            mov ecx, 0x10
        A_413158:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_413165
            mov byte ptr ds:[edi], al
        A_413165:
            inc esi
            inc edi
            loop A_413158
            pop edi
            pop ecx
            add edi, edx
            loop A_413151
            jmp A_41338d
        A_413174:
            mov ecx, dword ptr i
            mov eax, dword ptr g
            shl eax, 4
            add esi, eax
        A_41317f:
            push ecx
            push edi
            mov ecx, dword ptr u
        A_413184:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_413191
            mov byte ptr ds:[edi], al
        A_413191:
            inc esi
            inc edi
            loop A_413184
            add esi, dword ptr j
            pop edi
            pop ecx
            add edi, edx
            loop A_41317f
            jmp A_41338d
        A_4131a3:
            mov ecx, 0x10
        A_4131a8:
            push ecx
            push edi
            mov ecx, dword ptr o
            add esi, dword ptr f
        A_4131b0:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_4131bd
            mov byte ptr ds:[edi], al
        A_4131bd:
            inc esi
            inc edi
            loop A_4131b0
            mov eax, 0x10
            sub eax, dword ptr o
            sub eax, dword ptr f
            add esi, eax
            pop edi
            pop ecx
            add edi, edx
            loop A_4131a8
            jmp A_41338d
        A_4131d9:
            mov ecx, 0x10
        A_4131de:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_4131eb
            mov byte ptr ds:[edi], al
        A_4131eb:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_4131fa
            mov byte ptr ds:[edi], al
        A_4131fa:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_413209
            mov byte ptr ds:[edi], al
        A_413209:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_413218
            mov byte ptr ds:[edi], al
        A_413218:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_413227
            mov byte ptr ds:[edi], al
        A_413227:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_413236
            mov byte ptr ds:[edi], al
        A_413236:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_413245
            mov byte ptr ds:[edi], al
        A_413245:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_413254
            mov byte ptr ds:[edi], al
        A_413254:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_413263
            mov byte ptr ds:[edi], al
        A_413263:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_413272
            mov byte ptr ds:[edi], al
        A_413272:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_413281
            mov byte ptr ds:[edi], al
        A_413281:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_413290
            mov byte ptr ds:[edi], al
        A_413290:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_41329f
            mov byte ptr ds:[edi], al
        A_41329f:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_4132ae
            mov byte ptr ds:[edi], al
        A_4132ae:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_4132bd
            mov byte ptr ds:[edi], al
        A_4132bd:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_4132cc
            mov byte ptr ds:[edi], al
        A_4132cc:
            inc esi
            sub edi, 0xf
            add edi, edx
            loop A_4132d9
            jmp A_4132de
        A_4132d9:
            jmp A_4131de
        A_4132de:
            jmp A_41338d
        A_4132e3:
            mov ecx, 0x10
        A_4132e8:
            push ecx
            push edi
            mov ecx, dword ptr u
        A_4132ed:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_4132fa
            mov byte ptr ds:[edi], al
        A_4132fa:
            inc esi
            inc edi
            loop A_4132ed
            add esi, dword ptr j
            pop edi
            pop ecx
            add edi, edx
            loop A_4132e8
            jmp A_41338d
        A_41330c:
            mov ecx, dword ptr l
        A_41330f:
            push ecx
            push edi
            mov ecx, dword ptr o
            add esi, dword ptr f
        A_413317:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_413324
            mov byte ptr ds:[edi], al
        A_413324:
            inc esi
            inc edi
            loop A_413317
            mov eax, 0x10
            sub eax, dword ptr o
            sub eax, dword ptr f
            add esi, eax
            pop edi
            pop ecx
            add edi, edx
            loop A_41330f
            jmp A_41338d
        A_413340:
            mov ecx, dword ptr l
        A_413343:
            push ecx
            push edi
            mov ecx, 0x10
        A_41334a:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_413357
            mov byte ptr ds:[edi], al
        A_413357:
            inc esi
            inc edi
            loop A_41334a
            pop edi
            pop ecx
            add edi, edx
            loop A_413343
            jmp A_41338d
        A_413366:
            mov ecx, dword ptr l
        A_413369:
            push ecx
            push edi
            mov ecx, dword ptr u
        A_41336e:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_41337b
            mov byte ptr ds:[edi], al
        A_41337b:
            inc esi
            inc edi
            loop A_41336e
            add esi, dword ptr j
            pop edi
            pop ecx
            add edi, edx
            loop A_413369
            jmp A_41338d
        A_41338d:
            pop ebx
            pop edi
            pop ecx
            cmp dword ptr b, 1
            je A_4133a2
            add edi, 0x10
            jmp A_4133a5
        A_4133a2:
            add edi, dword ptr o
        A_4133a5:
            add ebx, 2
            loop A_4133af
            jmp A_4133cb
        A_4133af:
            mov dword ptr b, 0
            cmp ecx, 1
            jne A_4133c6
            mov dword ptr b, 2
        A_4133c6:
            jmp A_41303f
        A_4133cb:
            pop edi
            cmp dword ptr s, 1
            je A_4133e5
            mov eax, dword ptr g_45aba8
            shl eax, 4
            add edi, eax
            jmp A_4133f1
        A_4133e5:
            mov eax, dword ptr g_45aba8
            mov ecx, dword ptr i
        A_4133ed:
            add edi, eax
            loop A_4133ed
        A_4133f1:
            pop ebx
            mov eax, dword ptr e
            shl eax, 1
            add ebx, eax
            pop ecx
            loop A_413402
            jmp A_41341e
        A_413402:
            mov dword ptr s, 0
            cmp ecx, 1
            jne A_413419
            mov dword ptr s, 2
        A_413419:
            jmp A_413032
        A_41341e:
    }
    return 0;
}
