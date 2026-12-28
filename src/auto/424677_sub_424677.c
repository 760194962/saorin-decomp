// SYMBOL 0x45AA84 g_45aa84
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4
extern int pad0, pad1, pad2, pad3, pad4, pad5;     // moves the symbols that follow in the compiler's memory
extern int g_45aba8;
extern int g_45abc4;
extern int g_45aa84;

// FUNCTION 0x424677
int sub_424677(int a1, int a2, int a3, int a4, int a5, char a6)
{
    int j;
    int e;
    int p;
    int h;
    int i;
    int a;
    int d;
    int f;
    int c;
    int g;
    int b;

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
            mov ah, byte ptr a6
            mov ecx, dword ptr j
        A_424823:
            push ecx
            mov edx, ebx
            mov edi, esi
            mov ecx, dword ptr h
        A_42482b:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_424837
            mov byte ptr [ebx], ah
        A_424837:
            inc esi
            inc ebx
            loop A_42482b
            mov ebx, edx
            mov esi, edi
            add ebx, dword ptr g_45aba8
            add esi, dword ptr c
            pop ecx
            loop A_424823
    }
}
