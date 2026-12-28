// SYMBOL 0x45AA84 g_45aa84
// SYMBOL 0x45ABA0 g_45aba0
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4
extern int pad0, pad1, pad2, pad3, pad4, pad5, pad6;     // moves the symbols that follow in the compiler's memory
extern int g_45abc4;
extern int g_45aba8;
extern unsigned g_45aa84;
extern unsigned g_45aba0;

// FUNCTION 0x4251EB
int sub_4251eb(int a1, int a2, int a3)
{
    int d;
    int b;
    int h;
    int j;
    int f;
    int e;
    int i;
    int k;
    int a;
    int c;
    int g;
    int p;

    if ((unsigned)a2 < 0 || ((unsigned)g_45aba8 <= a2 || ((unsigned)a3 < 0 || (unsigned)g_45abc4 <= a3))) {
        return;
    }
    if (!g_45aa84 || !g_45aba0) {
        return;
    }
    k = a2 + 1;
    i = g_45aba8 - a2;
    e = a3 + 1;
    c = g_45abc4 - a3;
    if ((unsigned)a1 >= 100) {
        a1 = 99;
    }
    h = k - (unsigned)(k * a1) / 100;
    f = i - (unsigned)(i * a1) / 100;
    b = e - (unsigned)(e * a1) / 100;
    j = c - (unsigned)(a1 * c) / 100;
    a = g_45aba8 * a3 + a2 + g_45aa84;
    d = g_45aba8 * a3 + a2 + g_45aba0;
    __asm {
            mov ecx, dword ptr c
            mov esi, dword ptr d
            mov edi, dword ptr a
            xor edx, edx
    }
    p = 0;
    __asm {
        A_42531b:
            push ecx
            push esi
            push edi
            push edx
            mov edx, dword ptr i
            mov ecx, edx
            xor ebx, ebx
            mov dword ptr g, 0
        A_42532d:
            mov al, byte ptr [esi]
            mov byte ptr [edi], al
            inc edi
            inc dword ptr g
            add ebx, dword ptr f
            cmp ebx, edx
            jl A_42534c
            sub ebx, edx
            add esi, dword ptr g
            mov dword ptr g, 0
        A_42534c:
            loop A_42532d
            pop edx
            pop edi
            add edi, dword ptr g_45aba8
            pop esi
            inc dword ptr p
            add edx, dword ptr j
            cmp edx, dword ptr c
            jl A_42537b
            sub edx, dword ptr c
            mov ecx, dword ptr p
        A_42536c:
            add esi, dword ptr g_45aba8
            loop A_42536c
            mov dword ptr p, 0
        A_42537b:
            pop ecx
            loop A_42531b
            mov ecx, dword ptr e
            mov esi, dword ptr d
            mov edi, dword ptr a
            xor edx, edx
    }
    p = 0;
    __asm {
        A_425390:
            push ecx
            push esi
            push edi
            push edx
            mov edx, dword ptr i
            mov ecx, edx
            xor ebx, ebx
            mov dword ptr g, 0
        A_4253a2:
            mov al, byte ptr [esi]
            mov byte ptr [edi], al
            inc edi
            inc dword ptr g
            add ebx, dword ptr f
            cmp ebx, edx
            jl A_4253c1
            sub ebx, edx
            add esi, dword ptr g
            mov dword ptr g, 0
        A_4253c1:
            loop A_4253a2
            pop edx
            pop edi
            sub edi, dword ptr g_45aba8
            pop esi
            inc dword ptr p
            add edx, dword ptr b
            cmp edx, dword ptr e
            jl A_4253f0
            sub edx, dword ptr e
            mov ecx, dword ptr p
        A_4253e1:
            sub esi, dword ptr g_45aba8
            loop A_4253e1
            mov dword ptr p, 0
        A_4253f0:
            pop ecx
            loop A_425390
            mov ecx, dword ptr c
            mov esi, dword ptr d
            mov edi, dword ptr a
            xor edx, edx
    }
    p = 0;
    __asm {
        A_425405:
            push ecx
            push esi
            push edi
            push edx
            mov edx, dword ptr k
            mov ecx, edx
            xor ebx, ebx
            mov dword ptr g, 0
        A_425417:
            mov al, byte ptr [esi]
            mov byte ptr [edi], al
            dec edi
            inc dword ptr g
            add ebx, dword ptr h
            cmp ebx, edx
            jl A_425436
            sub ebx, edx
            sub esi, dword ptr g
            mov dword ptr g, 0
        A_425436:
            loop A_425417
            pop edx
            pop edi
            add edi, dword ptr g_45aba8
            pop esi
            inc dword ptr p
            add edx, dword ptr j
            cmp edx, dword ptr c
            jl A_425465
            sub edx, dword ptr c
            mov ecx, dword ptr p
        A_425456:
            add esi, dword ptr g_45aba8
            loop A_425456
            mov dword ptr p, 0
        A_425465:
            pop ecx
            loop A_425405
            mov ecx, dword ptr e
            mov esi, dword ptr d
            mov edi, dword ptr a
            xor edx, edx
    }
    p = 0;
    __asm {
        A_42547a:
            push ecx
            push esi
            push edi
            push edx
            mov edx, dword ptr k
            mov ecx, edx
            xor ebx, ebx
            mov dword ptr g, 0
        A_42548c:
            mov al, byte ptr [esi]
            mov byte ptr [edi], al
            dec edi
            inc dword ptr g
            add ebx, dword ptr h
            cmp ebx, edx
            jl A_4254ab
            sub ebx, edx
            sub esi, dword ptr g
            mov dword ptr g, 0
        A_4254ab:
            loop A_42548c
            pop edx
            pop edi
            sub edi, dword ptr g_45aba8
            pop esi
            inc dword ptr p
            add edx, dword ptr b
            cmp edx, dword ptr e
            jl A_4254da
            sub edx, dword ptr e
            mov ecx, dword ptr p
        A_4254cb:
            sub esi, dword ptr g_45aba8
            loop A_4254cb
            mov dword ptr p, 0
        A_4254da:
            pop ecx
            loop A_42547a
    }
}
