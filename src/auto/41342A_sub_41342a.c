// SYMBOL 0x43D070 g_43d070
// SYMBOL 0x45AA84 g_45aa84
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4
// SYMBOL 0x45B2A0 g_45b2a0
// SYMBOL 0x45B880 g_45b880
// SYMBOL 0x45B980 g_45b980
extern int g_43d070[];
extern int g_45aa84;
extern int g_45aba8;
extern int g_45abc4;
extern int g_45b2a0;
extern int g_45b880;
extern int g_45b980;

// FUNCTION 0x41342A
int sub_41342a(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16)
{
    int B;
    int A;
    int O;
    int C;
    int z;
    int H;
    int D;
    int E;
    int G;
    int P;
    int F;
    int K;
    int u[1];
    int r;
    int j;
    int k;
    int M;
    int s;
    int e;
    int x[1];
    int o;
    int N;
    int L;
    int h;
    int v;
    int f;
    int t;
    int d;
    int b;
    int q;
    int c;
    int n;
    int m;
    int y;
    int p;
    int i;
    int l;
    int w;
    int g;
    int a;

    if (!a3) {
        return 1;
    }
    if (!a6) {
        return 1;
    }
    if (!a16) {
        a15 = -1;
    }
    H = *(unsigned short *)a6;
    a6 += 2;
    p = *(unsigned short *)a3;
    a3 += 2;
    B = *(unsigned short *)a3;
    a3 += 2;
    a4 += *(short *)a3;
    a3 += 2;
    a5 += *(short *)a3;
    a3 += 2;
    if (a11) {
        q = *(unsigned short *)a12;
        a12 += 2;
        y = *(unsigned short *)a11;
        a11 += 2;
        N = *(unsigned short *)a11;
        a11 += 2;
    } else {
        q = 0;
        y = 0;
        N = 0;
    }
    b = 0;
    F = 0;
    P = g_45aba8 - 1;
    d = g_45abc4 - 1;
    v = y * 16;
    f = N * 16;
    p <<= 4;
    B <<= 4;
    a1 -= a4;
    a9 = a1 - (a7 - a9);
    a4 = 0;
    if (b > a9) {
        a1 += b - a9;
        a4 = b - a9;
        a9 = b;
    }
    if (P < a9) {
        return 1;
    }
    if (a4 >= p) {
        return 1;
    }
    a2 -= a5;
    a10 = a2 - (a8 - a10);
    i = a5;
    a5 = 0;
    if (F > a10) {
        a2 += F - a10;
        a5 = F - a10;
        a10 = F;
    }
    if (d < a10) {
        return 1;
    }
    if (a5 >= B) {
        return 1;
    }
    r = P + 1 - a9;
    C = p - a4;
    if (r > C) {
        r = C;
    }
    z = a4 & 15;
    a7 = a1;
    a1 = a4 >> 4;
    O = 16 - z;
    if (r >= O) {
        C = r - O;
        j = C & 15;
        L = 16 - j;
        K = (C >> 4) + 1;
        if (j > 0) {
            K++;
        } else {
            j = 16;
            L = 0;
        }
    } else {
        O = r;
        j = 0;
        L = z + O;
        K = 1;
    }
    g = d + 1 - a10;
    C = B - a5;
    if (g > C) {
        g = C;
    }
    k = a5 & 15;
    a8 = a2;
    a2 = a5 >> 4;
    l = 16 - k;
    if (g >= l) {
        C = g - l;
        M = C & 15;
        o = 16 - M;
        m = (C >> 4) + 1;
        if (M > 0) {
            m++;
        } else {
            M = 16;
            o = 0;
        }
    } else {
        l = g;
        M = 0;
        o = k + l;
        m = 1;
    }
    a = g_45aa84;
    a += g_45aba8 * a10 + a9;
    p >>= 4;
    B >>= 4;
    a3 += (a2 * p + a1) * 2;
    __asm {
            mov ebx, dword ptr a3
            mov edi, dword ptr a
            mov ecx, dword ptr m
            mov edx, dword ptr g_45aba8
    }
    E = 1;
    __asm {
        A_413837:
            push ecx
            push ebx
            push edi
            push dword ptr a7
            mov ecx, dword ptr K
            mov dword ptr s, 1
        A_413847:
            push ecx
            push edi
            push ebx
            xor eax, eax
            mov ax, word ptr [ebx]
            mov ebx, eax
            and eax, 0x3ff
            cmp eax, 0
            je A_414720
            cmp eax, dword ptr H
            jg A_414720
            dec eax
            shl eax, 8
            mov esi, dword ptr a6
            add esi, eax
            test ebx, 0x800
            jne A_4138e8
            test ebx, 0x400
            jne A_4138c2
            mov ebx, offset g_45b880
            mov ecx, 0x10
        A_413893:
            mov eax, dword ptr [esi]
            mov dword ptr [ebx], eax
            add esi, 4
            add ebx, 4
            mov eax, dword ptr [esi]
            mov dword ptr [ebx], eax
            add esi, 4
            add ebx, 4
            mov eax, dword ptr [esi]
            mov dword ptr [ebx], eax
            add esi, 4
            add ebx, 4
            mov eax, dword ptr [esi]
            mov dword ptr [ebx], eax
            add esi, 4
            add ebx, 4
            loop A_413893
            jmp A_413950
        A_4138c2:
            mov ebx, offset g_45b880
            add ebx, 0xf
            mov ecx, 0x10
        A_4138cf:
            push ecx
            mov ecx, 0x10
        A_4138d5:
            mov al, byte ptr [esi]
            mov byte ptr [ebx], al
            inc esi
            dec ebx
            loop A_4138d5
            add ebx, 0x20
            pop ecx
            loop A_4138cf
            jmp A_413950
        A_4138e8:
            test ebx, 0x400
            jne A_413933
            mov ebx, offset g_45b880
            add ebx, 0xf0
            mov ecx, 0x10
        A_413904:
            mov eax, dword ptr [esi]
            mov dword ptr [ebx], eax
            add esi, 4
            add ebx, 4
            mov eax, dword ptr [esi]
            mov dword ptr [ebx], eax
            add esi, 4
            add ebx, 4
            mov eax, dword ptr [esi]
            mov dword ptr [ebx], eax
            add esi, 4
            add ebx, 4
            mov eax, dword ptr [esi]
            mov dword ptr [ebx], eax
            add esi, 4
            sub ebx, 0x1c
            loop A_413904
            jmp A_413950
        A_413933:
            mov ebx, offset g_45b880
            add ebx, 0xff
            mov ecx, 0x100
        A_413943:
            mov al, byte ptr [esi]
            mov byte ptr [ebx], al
            inc esi
            dec ebx
            loop A_413943
            jmp A_413950
        A_413950:
            cmp dword ptr a14, -1
            je A_41397a
            mov eax, dword ptr a14
            and eax, 0xff
            mov ecx, 0x100
            mov ebx, offset g_45b880
        A_41396c:
            cmp byte ptr [ebx], 0
            je A_413977
            mov byte ptr [ebx], al
        A_413977:
            inc ebx
            loop A_41396c
        A_41397a:
            cmp dword ptr a15, -1
            je A_4139b1
            mov eax, dword ptr a15
            and eax, 0xff
            mov ecx, 0x100
            mov esi, dword ptr a16
            mov ebx, offset g_45b880
        A_413999:
            cmp byte ptr [esi], 0
            je A_4139ad
            cmp byte ptr [ebx], 0
            je A_4139ad
            mov byte ptr [ebx], al
        A_4139ad:
            inc esi
            inc ebx
            loop A_413999
        A_4139b1:
            push edx
            push edi
            cmp dword ptr a11, 0
            je A_4143dd
            mov dword ptr u, 0
            mov dword ptr e, 0
            mov dword ptr D, 0
            mov dword ptr t, 0
            mov eax, dword ptr v
            sub eax, 0x10
            mov dword ptr C, eax
            cmp dword ptr a7, -0x10
            jle A_413b78
            cmp dword ptr a7, 0
            jge A_413b78
            mov eax, dword ptr f
            sub eax, 0x10
            mov dword ptr C, eax
            cmp dword ptr a8, -0x10
            jle A_413a51
            cmp dword ptr a8, 0
            jge A_413a51
            mov eax, dword ptr a7
            add eax, 0x10
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            add eax, 0x10
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr t, edx
            jmp A_413b73
        A_413a51:
            cmp dword ptr a8, 0
            jl A_413b20
            mov eax, dword ptr a8
            cmp dword ptr C, eax
            jl A_413b20
            test byte ptr a8, 0xf
            jne A_413aac
            mov eax, dword ptr a7
            add eax, 0x10
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr D, edx
            jmp A_413b1b
        A_413aac:
            mov eax, dword ptr a7
            add eax, 0x10
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr D, edx
            mov eax, dword ptr a7
            add eax, 0x10
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            add eax, 0x10
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr t, edx
        A_413b1b:
            jmp A_413b73
        A_413b20:
            mov eax, dword ptr a8
            cmp dword ptr C, eax
            jge A_413b73
            mov eax, dword ptr a8
            cmp dword ptr f, eax
            jle A_413b73
            mov eax, dword ptr a7
            add eax, 0x10
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr D, edx
            jmp A_413b73
        A_413b73:
            jmp A_414125
        A_413b78:
            cmp dword ptr a7, 0
            jl A_413f9a
            mov eax, dword ptr C
            cmp dword ptr a7, eax
            jg A_413f9a
            test byte ptr a7, 0xf
            jne A_413d13
            mov eax, dword ptr f
            sub eax, 0x10
            mov dword ptr C, eax
            cmp dword ptr a8, -0x10
            jle A_413bf0
            cmp dword ptr a8, 0
            jge A_413bf0
            mov eax, dword ptr a7
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            add eax, 0x10
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr e, edx
            jmp A_413d0e
        A_413bf0:
            cmp dword ptr a8, 0
            jl A_413cbe
            mov eax, dword ptr a8
            cmp dword ptr C, eax
            jl A_413cbe
            test byte ptr a8, 0xf
            jne A_413c50
            mov eax, dword ptr a7
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            lea ecx, [ecx*2]
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            mov edx, 0
            mov dx, word ptr [eax + ecx]
            mov dword ptr u, edx
            jmp A_413cb9
        A_413c50:
            mov eax, dword ptr a7
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr u, edx
            mov eax, dword ptr a7
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            add eax, 0x10
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr e, edx
        A_413cb9:
            jmp A_413d0e
        A_413cbe:
            mov eax, dword ptr a8
            cmp dword ptr C, eax
            jge A_413d0e
            mov eax, dword ptr a8
            cmp dword ptr f, eax
            jle A_413d0e
            mov eax, dword ptr a7
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr u, edx
            jmp A_413d0e
        A_413d0e:
            jmp A_413f95
        A_413d13:
            mov eax, dword ptr f
            sub eax, 0x10
            mov dword ptr C, eax
            cmp dword ptr a8, -0x10
            jle A_413da4
            cmp dword ptr a8, 0
            jge A_413da4
            mov eax, dword ptr a7
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            add eax, 0x10
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr e, edx
            mov eax, dword ptr a7
            add eax, 0x10
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            add eax, 0x10
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr t, edx
            jmp A_413f95
        A_413da4:
            cmp dword ptr a8, 0
            jl A_413f0f
            mov eax, dword ptr a8
            cmp dword ptr C, eax
            jl A_413f0f
            test byte ptr a8, 0xf
            jne A_413e32
            mov eax, dword ptr a7
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr u, edx
            mov eax, dword ptr a7
            add eax, 0x10
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr D, edx
            jmp A_413f0a
        A_413e32:
            mov eax, dword ptr a7
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr u, edx
            mov eax, dword ptr a7
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            add eax, 0x10
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr e, edx
            mov eax, dword ptr a7
            add eax, 0x10
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr D, edx
            mov eax, dword ptr a7
            add eax, 0x10
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            add eax, 0x10
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr t, edx
        A_413f0a:
            jmp A_413f95
        A_413f0f:
            mov eax, dword ptr a8
            cmp dword ptr C, eax
            jge A_413f95
            mov eax, dword ptr a8
            cmp dword ptr f, eax
            jle A_413f95
            mov eax, dword ptr a7
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr u, edx
            mov eax, dword ptr a7
            add eax, 0x10
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr D, edx
            jmp A_413f95
        A_413f95:
            jmp A_414125
        A_413f9a:
            mov eax, dword ptr C
            cmp dword ptr a7, eax
            jle A_414125
            mov eax, dword ptr v
            cmp dword ptr a7, eax
            jge A_414125
            mov eax, dword ptr f
            sub eax, 0x10
            mov dword ptr C, eax
            cmp dword ptr a8, -0x10
            jle A_41400a
            cmp dword ptr a8, 0
            jge A_41400a
            mov eax, dword ptr a7
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            add eax, 0x10
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr e, edx
            jmp A_414120
        A_41400a:
            cmp dword ptr a8, 0
            jl A_4140d0
            mov eax, dword ptr a8
            cmp dword ptr C, eax
            jl A_4140d0
            test byte ptr a8, 0xf
            jne A_414062
            mov eax, dword ptr a7
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr u, edx
            jmp A_4140cb
        A_414062:
            mov eax, dword ptr a7
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr u, edx
            mov eax, dword ptr a7
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            add eax, 0x10
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr e, edx
        A_4140cb:
            jmp A_414120
        A_4140d0:
            mov eax, dword ptr a8
            cmp dword ptr C, eax
            jge A_414120
            mov eax, dword ptr a8
            cmp dword ptr f, eax
            jle A_414120
            mov eax, dword ptr a7
            sar eax, 4
            mov dword ptr n, eax
            mov eax, dword ptr a8
            sar eax, 4
            imul eax, dword ptr y
            mov dword ptr A, eax
            mov eax, dword ptr A
            mov ecx, dword ptr n
            add ecx, ecx
            lea eax, [ecx + eax*2]
            mov ecx, dword ptr a11
            xor edx, edx
            mov dx, word ptr [eax + ecx]
            mov dword ptr u, edx
            jmp A_414120
        A_414120:
            jmp A_414125
        A_414125:
            mov eax, dword ptr u
            sar eax, 0xc
            mov dword ptr x, eax
            mov eax, dword ptr e
            sar eax, 0xc
            mov dword ptr h, eax
            mov eax, dword ptr D
            sar eax, 0xc
            mov dword ptr G, eax
            mov eax, dword ptr t
            sar eax, 0xc
            mov dword ptr w, eax
            and dword ptr u, 0x3ff
            and dword ptr e, 0x3ff
            and dword ptr D, 0x3ff
            and dword ptr t, 0x3ff
            cmp dword ptr a13, 0
            je A_4141ab
            mov eax, dword ptr u
            mov ecx, dword ptr a13
            xor edx, edx
            mov dx, word ptr [ecx + eax*2]
            mov dword ptr u, edx
            mov eax, dword ptr e
            mov ecx, dword ptr a13
            xor edx, edx
            mov dx, word ptr [ecx + eax*2]
            mov dword ptr e, edx
            mov eax, dword ptr D
            mov ecx, dword ptr a13
            xor edx, edx
            mov dx, word ptr [ecx + eax*2]
            mov dword ptr D, edx
            mov eax, dword ptr t
            mov ecx, dword ptr a13
            xor edx, edx
            mov dx, word ptr [ecx + eax*2]
            mov dword ptr t, edx
        A_4141ab:
            mov eax, dword ptr h
            add eax, dword ptr G
            add eax, dword ptr w
            add eax, dword ptr x
            mov dword ptr C, eax
            mov eax, dword ptr i
            mov ecx, dword ptr a2
            shl ecx, 4
            sub eax, ecx
            mov dword ptr c, eax
            cmp dword ptr E, 1
            jne A_4141dc
            xor eax, eax
            sub eax, dword ptr k
            neg eax
            sub dword ptr c, eax
        A_4141dc:
            cmp dword ptr C, 0
            je A_4143dd
            mov ecx, 4
            mov edx, 0
        A_4141f0:
            push ecx
            push edx
            mov edi, edx
            mov ecx, dword ptr ds:g_43d070[edi]
            mov edx, dword ptr ds:x[edi]
            mov eax, dword ptr ds:u[edi]
            mov ebx, offset g_45b2a0
            add ebx, ecx
            mov edi, offset g_45b980
            add edi, ecx
            cmp edx, 0
            je A_414294
            cmp eax, 0
            je A_414294
            cmp eax, dword ptr q
            jg A_414294
            mov ecx, edx
            shl edx, 8
            or edx, ecx
            shl edx, 8
            or edx, ecx
            shl edx, 8
            or edx, ecx
            dec eax
            shl eax, 8
            mov esi, dword ptr a12
            add esi, eax
            mov ecx, 0x10
        A_41424d:
            mov eax, dword ptr [esi]
            mov dword ptr [ebx], eax
            mov dword ptr ds:[edi], edx
            add esi, 4
            add ebx, 4
            add edi, 4
            mov eax, dword ptr [esi]
            mov dword ptr [ebx], eax
            mov dword ptr ds:[edi], edx
            add esi, 4
            add ebx, 4
            add edi, 4
            mov eax, dword ptr [esi]
            mov dword ptr [ebx], eax
            mov dword ptr ds:[edi], edx
            add esi, 4
            add ebx, 4
            add edi, 4
            mov eax, dword ptr [esi]
            mov dword ptr [ebx], eax
            mov dword ptr ds:[edi], edx
            add esi, 4
            add ebx, 0x14
            add edi, 0x14
            loop A_41424d
            jmp A_4142c9
        A_414294:
            xor eax, eax
            mov ecx, 0x10
        A_41429b:
            mov dword ptr [ebx], eax
            mov dword ptr ds:[edi], eax
            add ebx, 4
            add edi, 4
            mov dword ptr [ebx], eax
            mov dword ptr ds:[edi], eax
            add ebx, 4
            add edi, 4
            mov dword ptr [ebx], eax
            mov dword ptr ds:[edi], eax
            add ebx, 4
            add edi, 4
            mov dword ptr [ebx], eax
            mov dword ptr ds:[edi], eax
            add ebx, 0x14
            add edi, 0x14
            loop A_41429b
        A_4142c9:
            pop edx
            pop ecx
            add edx, 4
            loop A_4142d5
            jmp A_4142da
        A_4142d5:
            jmp A_4141f0
        A_4142da:
            mov eax, dword ptr a7
            cmp eax, 0
            jge A_4142fa
            neg eax
            and eax, 0xf
            mov ebx, 0x10
            sub ebx, eax
            and ebx, 0xf
            jmp A_4142ff
        A_4142fa:
            and eax, 0xf
            mov ebx, eax
        A_4142ff:
            mov eax, dword ptr a8
            cmp eax, 0
            jge A_41431f
            neg eax
            and eax, 0xf
            mov ecx, 0x10
            sub ecx, eax
            and ecx, 0xf
            jmp A_414324
        A_41431f:
            and eax, 0xf
            mov ecx, eax
        A_414324:
            mov esi, offset g_45b2a0
            mov edi, offset g_45b980
            shl ecx, 5
            add esi, ecx
            add esi, ebx
            add edi, ecx
            add edi, ebx
            mov ebx, offset g_45b880
            cmp dword ptr E, 1
            jne A_41435c
            mov eax, dword ptr k
            mov ecx, 0x10
            sub ecx, eax
            shl eax, 4
            add ebx, eax
            jmp A_414361
        A_41435c:
            mov ecx, 0x10
        A_414361:
            cmp dword ptr s, 1
            jne A_41437c
            mov eax, dword ptr z
            mov edx, 0x10
            sub edx, eax
            add ebx, eax
            jmp A_414381
        A_41437c:
            mov edx, 0x10
        A_414381:
            push ecx
            push ebx
            push esi
            push edi
            push edx
            mov ecx, edx
        A_414388:
            mov eax, dword ptr c
            cmp eax, 0
            jle A_4143ab
            mov edx, eax
            shr edx, 4
            and eax, 0xf
            cmp eax, 0
            jle A_4143a6
            inc edx
        A_4143a6:
            jmp A_4143b0
        A_4143ab:
            mov edx, 0
        A_4143b0:
            xor eax, eax
            cmp byte ptr [esi], al
            je A_4143c5
            cmp dl, byte ptr ds:[edi]
            jge A_4143c5
            mov byte ptr [ebx], al
        A_4143c5:
            inc esi
            inc edi
            inc ebx
            loop A_414388
            dec dword ptr c
            pop edx
            pop edi
            add edi, 0x20
            pop esi
            add esi, 0x20
            pop ebx
            add ebx, 0x10
            pop ecx
            loop A_414381
        A_4143dd:
            pop edi
            pop edx
            mov esi, offset g_45b880
            cmp dword ptr E, 0
            je A_41442a
            cmp dword ptr E, 1
            je A_414407
            cmp dword ptr E, 2
            je A_41444d
            jmp A_414720
        A_414407:
            cmp dword ptr s, 0
            je A_4144b5
            cmp dword ptr s, 1
            je A_414470
            cmp dword ptr s, 2
            je A_4144e6
            jmp A_414720
        A_41442a:
            cmp dword ptr s, 0
            je A_414557
            cmp dword ptr s, 1
            je A_41451b
            cmp dword ptr s, 2
            je A_414661
            jmp A_414720
        A_41444d:
            cmp dword ptr s, 0
            je A_4146ca
            cmp dword ptr s, 1
            je A_41468d
            cmp dword ptr s, 2
            je A_4146f3
            jmp A_414720
        A_414470:
            mov ecx, dword ptr l
            mov eax, dword ptr k
            shl eax, 4
            add esi, eax
        A_41447e:
            push ecx
            push edi
            mov ecx, dword ptr O
            add esi, dword ptr z
        A_414489:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414496
            mov byte ptr ds:[edi], al
        A_414496:
            inc esi
            inc edi
            loop A_414489
            mov eax, 0x10
            sub eax, dword ptr O
            sub eax, dword ptr z
            add esi, eax
            pop edi
            pop ecx
            add edi, edx
            loop A_41447e
            jmp A_414720
        A_4144b5:
            mov ecx, dword ptr l
            mov eax, dword ptr k
            shl eax, 4
            add esi, eax
        A_4144c3:
            push ecx
            push edi
            mov ecx, 0x10
        A_4144ca:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_4144d7
            mov byte ptr ds:[edi], al
        A_4144d7:
            inc esi
            inc edi
            loop A_4144ca
            pop edi
            pop ecx
            add edi, edx
            loop A_4144c3
            jmp A_414720
        A_4144e6:
            mov ecx, dword ptr l
            mov eax, dword ptr k
            shl eax, 4
            add esi, eax
        A_4144f4:
            push ecx
            push edi
            mov ecx, dword ptr j
        A_4144f9:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414506
            mov byte ptr ds:[edi], al
        A_414506:
            inc esi
            inc edi
            loop A_4144f9
            add esi, dword ptr L
            pop edi
            pop ecx
            add edi, edx
            loop A_4144f4
            jmp A_414720
        A_41451b:
            mov ecx, 0x10
        A_414520:
            push ecx
            push edi
            mov ecx, dword ptr O
            add esi, dword ptr z
        A_41452b:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414538
            mov byte ptr ds:[edi], al
        A_414538:
            inc esi
            inc edi
            loop A_41452b
            mov eax, 0x10
            sub eax, dword ptr O
            sub eax, dword ptr z
            add esi, eax
            pop edi
            pop ecx
            add edi, edx
            loop A_414520
            jmp A_414720
        A_414557:
            mov ecx, 0x10
        A_41455c:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414569
            mov byte ptr ds:[edi], al
        A_414569:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414578
            mov byte ptr ds:[edi], al
        A_414578:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414587
            mov byte ptr ds:[edi], al
        A_414587:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414596
            mov byte ptr ds:[edi], al
        A_414596:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_4145a5
            mov byte ptr ds:[edi], al
        A_4145a5:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_4145b4
            mov byte ptr ds:[edi], al
        A_4145b4:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_4145c3
            mov byte ptr ds:[edi], al
        A_4145c3:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_4145d2
            mov byte ptr ds:[edi], al
        A_4145d2:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_4145e1
            mov byte ptr ds:[edi], al
        A_4145e1:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_4145f0
            mov byte ptr ds:[edi], al
        A_4145f0:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_4145ff
            mov byte ptr ds:[edi], al
        A_4145ff:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_41460e
            mov byte ptr ds:[edi], al
        A_41460e:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_41461d
            mov byte ptr ds:[edi], al
        A_41461d:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_41462c
            mov byte ptr ds:[edi], al
        A_41462c:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_41463b
            mov byte ptr ds:[edi], al
        A_41463b:
            inc esi
            inc edi
            mov al, byte ptr [esi]
            cmp al, 0
            je A_41464a
            mov byte ptr ds:[edi], al
        A_41464a:
            inc esi
            sub edi, 0xf
            add edi, edx
            loop A_414657
            jmp A_41465c
        A_414657:
            jmp A_41455c
        A_41465c:
            jmp A_414720
        A_414661:
            mov ecx, 0x10
        A_414666:
            push ecx
            push edi
            mov ecx, dword ptr j
        A_41466b:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_414678
            mov byte ptr ds:[edi], al
        A_414678:
            inc esi
            inc edi
            loop A_41466b
            add esi, dword ptr L
            pop edi
            pop ecx
            add edi, edx
            loop A_414666
            jmp A_414720
        A_41468d:
            mov ecx, dword ptr M
        A_414693:
            push ecx
            push edi
            mov ecx, dword ptr O
            add esi, dword ptr z
        A_41469e:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_4146ab
            mov byte ptr ds:[edi], al
        A_4146ab:
            inc esi
            inc edi
            loop A_41469e
            mov eax, 0x10
            sub eax, dword ptr O
            sub eax, dword ptr z
            add esi, eax
            pop edi
            pop ecx
            add edi, edx
            loop A_414693
            jmp A_414720
        A_4146ca:
            mov ecx, dword ptr M
        A_4146d0:
            push ecx
            push edi
            mov ecx, 0x10
        A_4146d7:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_4146e4
            mov byte ptr ds:[edi], al
        A_4146e4:
            inc esi
            inc edi
            loop A_4146d7
            pop edi
            pop ecx
            add edi, edx
            loop A_4146d0
            jmp A_414720
        A_4146f3:
            mov ecx, dword ptr M
        A_4146f9:
            push ecx
            push edi
            mov ecx, dword ptr j
        A_4146fe:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_41470b
            mov byte ptr ds:[edi], al
        A_41470b:
            inc esi
            inc edi
            loop A_4146fe
            add esi, dword ptr L
            pop edi
            pop ecx
            add edi, edx
            loop A_4146f9
            jmp A_414720
        A_414720:
            pop ebx
            pop edi
            pop ecx
            cmp dword ptr s, 1
            je A_41473c
            mov eax, 0x10
            add edi, eax
            add dword ptr a7, eax
            jmp A_414747
        A_41473c:
            mov eax, dword ptr O
            add edi, eax
            add dword ptr a7, eax
        A_414747:
            add ebx, 2
            loop A_414751
            jmp A_41476d
        A_414751:
            mov dword ptr s, 0
            cmp ecx, 1
            jne A_414768
            mov dword ptr s, 2
        A_414768:
            jmp A_413847
        A_41476d:
            pop dword ptr a7
            pop edi
            cmp dword ptr E, 1
            je A_414792
            mov eax, dword ptr g_45aba8
            shl eax, 4
            add edi, eax
            mov eax, 0x10
            add dword ptr a8, eax
            jmp A_4147a8
        A_414792:
            mov eax, dword ptr g_45aba8
            mov ebx, dword ptr a8
            mov ecx, dword ptr l
        A_4147a0:
            add edi, eax
            inc ebx
            loop A_4147a0
            mov dword ptr a8, ebx
        A_4147a8:
            inc dword ptr a2
            pop ebx
            mov eax, dword ptr p
            shl eax, 1
            add ebx, eax
            pop ecx
            loop A_4147bc
            jmp A_4147d8
        A_4147bc:
            mov dword ptr E, 0
            cmp ecx, 1
            jne A_4147d3
            mov dword ptr E, 2
        A_4147d3:
            jmp A_413837
        A_4147d8:
    }
    return 0;
}
