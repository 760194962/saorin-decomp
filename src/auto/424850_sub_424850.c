// SYMBOL 0x45AA84 g_45aa84
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4
extern int pad0, pad1, pad2, pad3, pad4, pad5;     // moves the symbols that follow in the compiler's memory
extern int g_45aa84;
extern int g_45abc4;
extern int g_45aba8;

// FUNCTION 0x424850
int sub_424850(int a1, int a2, int a3, int a4, int a5)
{
    int b;
    int a;
    int e;
    int j;
    int i;
    int h;
    int d;
    int p;
    int f;
    int c;
    int g;

    i = a5;
    c = *(unsigned short *)i;
    g = *(unsigned short *)(i + 2);
    a5 += 4;
    if (c <= 0) {
        return 1;
    }
    if (g <= 0) {
        return 1;
    }
    a1 -= a3;
    a3 = 0;
    a2 -= a4;
    a4 = 0;
    if (g_45aba8 <= a1) {
        return 1;
    }
    if (g_45abc4 <= a2) {
        return 1;
    }
    if (a1 < 0) {
        e = -a1;
        h = a1 + c;
        if (h <= 0) {
            return 1;
        }
        p = 0;
    } else {
        e = 0;
        h = c;
        p = a1;
    }
    d = g_45aba8 - p;
    if (d < h) {
        h = d;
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
    d = g_45abc4 - b;
    if (d < j) {
        j = d;
    }
    a5 += c * f + e;
    a = g_45aa84;
    a += g_45aba8 * b + p;
    __asm {
            mov ebx, dword ptr a
            mov esi, dword ptr a5
            mov ecx, dword ptr j
        A_4249f9:
            push ecx
            mov edx, ebx
            mov edi, esi
            mov ecx, dword ptr h
        A_424a01:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_424a0d
            mov byte ptr [ebx], al
        A_424a0d:
            inc esi
            inc ebx
            loop A_424a01
            mov ebx, edx
            mov esi, edi
            add ebx, dword ptr g_45aba8
            add esi, dword ptr c
            pop ecx
            loop A_4249f9
    }
}
