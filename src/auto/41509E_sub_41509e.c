// SYMBOL 0x45AA84 g_45aa84
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4
extern int pad0, pad1;     // moves the symbols that follow in the compiler's memory
extern int g_45aba8;
extern int g_45aa84;
extern int g_45abc4;

// FUNCTION 0x41509E
int sub_41509e(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
    int q;
    int v;
    int m;
    int K;
    int s;
    int x;
    int a;
    int c;
    int u;
    int t;
    int d;
    int L;
    int r;
    int w;
    int n;
    int y;
    int P;
    int b;
    int k;
    int o;
    int e;
    int z;
    int i;
    int g;
    int l;
    int p;
    int h;
    int f;
    int j;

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
        if (a3 >= q) {
            a1 = 0;
        } else {
            a1 += q - a3;
            a3 = q;
        }
    } else {
        a1 += q;
        a3 = q;
    }
    if (a3 > P) {
        return 1;
    }
    if (a1 >= w) {
        return 1;
    }
    if ((a2 -= a4) < 0) {
        a4 = -a2;
        if (a4 >= f) {
            a2 = 0;
        } else {
            a2 += f - a4;
            a4 = f;
        }
    } else {
        a2 += f;
        a4 = f;
    }
    if (a4 > t) {
        return 1;
    }
    if (a2 >= L) {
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
    if (o <= b) {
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
    if (z <= v) {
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
        n = z + y;
        K = 1;
    }
    a = g_45aa84;
    a += g_45aba8 * a4 + a3;
    w >>= 4;
    L >>= 4;
    a5 += (a2 * w + a1) * 2;
    __asm {
            mov ebx, dword ptr a5
            mov edi, dword ptr a
            mov ecx, dword ptr K
            mov edx, dword ptr g_45aba8
    }
    u = 1;
    __asm {
        A_415473:
            push ecx
            push ebx
            push edi
            mov ecx, dword ptr j
            mov dword ptr s, 1
        A_415480:
            push ecx
            push edi
            push ebx
            xor eax, eax
            mov ax, word ptr [ebx]
            and eax, 0x3ff
            cmp eax, 0
            je A_4155a6
            cmp eax, dword ptr i
            jg A_4155a6
            cmp dword ptr a7, 0
            je A_4154b6
            shl eax, 1
            mov ebx, dword ptr a7
            add ebx, eax
            xor eax, eax
            mov ax, word ptr [ebx]
        A_4154b6:
            dec eax
            shl eax, 8
            mov esi, dword ptr a6
            add esi, eax
            mov dword ptr c, 0
            mov dword ptr e, 0
            cmp dword ptr u, 0
            je A_415503
            cmp dword ptr u, 2
            je A_4154f4
            mov ecx, dword ptr z
            mov eax, dword ptr y
            mov dword ptr r, eax
            shl eax, 4
            add esi, eax
            jmp A_41550f
        A_4154f4:
            mov ecx, dword ptr l
            mov dword ptr r, 0
            jmp A_41550f
        A_415503:
            mov ecx, 0x10
            mov dword ptr r, 0
        A_41550f:
            mov eax, dword ptr r
            and eax, dword ptr m
            jne A_415594
            inc dword ptr e
            mov dword ptr c, 0
            push ecx
            push edi
            push esi
            cmp dword ptr s, 0
            je A_41555b
            cmp dword ptr s, 2
            je A_41554c
            mov ecx, dword ptr o
            mov eax, dword ptr x
            add esi, eax
            mov dword ptr p, eax
            jmp A_415567
        A_41554c:
            mov ecx, dword ptr h
            mov dword ptr p, 0
            jmp A_415567
        A_41555b:
            mov ecx, 0x10
            mov dword ptr p, 0
        A_415567:
            mov eax, dword ptr p
            and eax, dword ptr m
            jne A_41557c
            inc dword ptr c
            mov al, byte ptr [esi]
            mov byte ptr ds:[edi], al
            inc edi
        A_41557c:
            inc esi
            inc dword ptr p
            loop A_415567
            pop esi
            add esi, 0x10
            pop edi
            add edi, edx
            inc dword ptr r
            pop ecx
            loop A_4155a1
            jmp A_415695
        A_415594:
            add esi, 0x10
            inc dword ptr r
            loop A_4155a1
            jmp A_415695
        A_4155a1:
            jmp A_41550f
        A_4155a6:
            cmp dword ptr u, 0
            jne A_4155c8
            cmp dword ptr s, 0
            jne A_4155c8
            mov eax, dword ptr g
            mov dword ptr e, eax
            mov dword ptr c, eax
            jmp A_415695
        A_4155c8:
            mov dword ptr c, 0
            mov dword ptr e, 0
            cmp dword ptr u, 0
            je A_415607
            cmp dword ptr u, 2
            je A_4155f8
            mov ecx, dword ptr z
            mov eax, dword ptr y
            mov dword ptr r, eax
            jmp A_415613
        A_4155f8:
            mov ecx, dword ptr l
            mov dword ptr r, 0
            jmp A_415613
        A_415607:
            mov ecx, 0x10
            mov dword ptr r, 0
        A_415613:
            mov eax, dword ptr r
            and eax, dword ptr m
            jne A_415686
            inc dword ptr e
            mov dword ptr c, 0
            push ecx
            cmp dword ptr s, 0
            je A_41565b
            cmp dword ptr s, 2
            je A_41564c
            mov ecx, dword ptr o
            mov eax, dword ptr x
            mov dword ptr p, eax
            jmp A_415667
        A_41564c:
            mov ecx, dword ptr h
            mov dword ptr p, 0
            jmp A_415667
        A_41565b:
            mov ecx, 0x10
            mov dword ptr p, 0
        A_415667:
            mov eax, dword ptr p
            and eax, dword ptr m
            jne A_415676
            inc dword ptr c
        A_415676:
            inc dword ptr p
            loop A_415667
            inc dword ptr r
            pop ecx
            loop A_415690
            jmp A_415695
        A_415686:
            inc dword ptr r
            loop A_415690
            jmp A_415695
        A_415690:
            jmp A_415613
        A_415695:
            pop ebx
            pop edi
            pop ecx
            add edi, dword ptr c
            add ebx, 2
            loop A_4156a5
            jmp A_4156c1
        A_4156a5:
            mov dword ptr s, 0
            cmp ecx, 1
            jne A_4156bc
            mov dword ptr s, 2
        A_4156bc:
            jmp A_415480
        A_4156c1:
            pop edi
            mov eax, dword ptr g_45aba8
            mov ecx, dword ptr e
            cmp ecx, 0
            je A_4156d7
        A_4156d3:
            add edi, eax
            loop A_4156d3
        A_4156d7:
            pop ebx
            mov eax, dword ptr w
            shl eax, 1
            add ebx, eax
            pop ecx
            loop A_4156e8
            jmp A_415704
        A_4156e8:
            mov dword ptr u, 0
            cmp ecx, 1
            jne A_4156ff
            mov dword ptr u, 2
        A_4156ff:
            jmp A_415473
        A_415704:
    }
    return 0;
}
