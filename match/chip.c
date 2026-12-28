#include <windows.h>

extern int pad0, pad1, pad2, pad3, pad4;     // moves the symbols that follow in the compiler's memory

int file_ask();
int file_load_ask();
int pal_load_file();
int path_set_ext();
int chip_draw_digit(int a1, int a2, unsigned char a3);
int chip_draw_number(int a1, int a2, int a3);
int map_copy(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12);

extern int g_screen_w;
extern int g_screen;
extern int g_screen_h;
extern int g_chip_quarter[];
extern int g_chip_mask;
extern int g_chip;
extern int g_chip_tmp;
extern int g_digit[];
extern int g_digit_pos[];

// FUNCTION 0x411C30
int scene_init(int a1)
{
    *(int *)a1 = 0;
    *(int *)(a1 + 4) = 0;
    *(int *)(a1 + 8) = 0;
    *(int *)(a1 + 12) = 0;
    *(int *)(a1 + 16) = 0;
    *(int *)(a1 + 20) = 0;
    *(int *)(a1 + 24) = 0;
    *(int *)(a1 + 28) = 0;
    *(int *)(a1 + 32) = 0;
    *(int *)(a1 + 36) = 0;
    *(int *)(a1 + 40) = 0;
    *(int *)(a1 + 44) = 0;
    *(int *)(a1 + 48) = 0;
    *(int *)(a1 + 52) = 0;
}

// FUNCTION 0x411CC6
int scene_load(int a1, int a2, int a3, int a4, int a5, int a6)
{
    int a;
    int p;

    if (a2 && file_ask(a2, 0, 0)) {
        if (*(int *)a1) {
            GlobalUnlock(*(int *)a1);
            GlobalFree(*(int *)a1);
            *(int *)a1 = 0;
            *(int *)(a1 + 4) = 0;
        }
        file_load_ask(a2, a1);
        *(int *)(a1 + 4) = GlobalLock(*(int *)a1);
    }
    if (a4 && file_ask(a4, 0, 0)) {
        if (*(int *)(a1 + 24)) {
            GlobalUnlock(*(int *)(a1 + 24));
            GlobalFree(*(int *)(a1 + 24));
            *(int *)(a1 + 24) = 0;
            *(int *)(a1 + 28) = 0;
        }
        file_load_ask(a4, a1 + 24);
        *(int *)(a1 + 28) = GlobalLock(*(int *)(a1 + 24));
    }
    if (a6 && file_ask(a6, 0, 0)) {
        if (*(int *)(a1 + 48)) {
            GlobalUnlock(*(int *)(a1 + 48));
            GlobalFree(*(int *)(a1 + 48));
            *(int *)(a1 + 48) = 0;
            *(int *)(a1 + 52) = 0;
        }
        file_load_ask(a6, a1 + 48);
        *(int *)(a1 + 52) = GlobalLock(*(int *)(a1 + 48));
    }
    if (a3 && file_ask(a3, 0, 0)) {
        if (*(int *)(a1 + 8)) {
            GlobalUnlock(*(int *)(a1 + 8));
            GlobalFree(*(int *)(a1 + 8));
            *(int *)(a1 + 8) = 0;
            *(int *)(a1 + 12) = 0;
        }
        file_load_ask(a3, a1 + 8);
        *(int *)(a1 + 12) = GlobalLock(*(int *)(a1 + 8));
        path_set_ext(a3, "c16");
        pal_load_file(a3);
        if (*(int *)(a1 + 16)) {
            GlobalUnlock(*(int *)(a1 + 16));
            GlobalFree(*(int *)(a1 + 16));
            *(int *)(a1 + 16) = 0;
            *(int *)(a1 + 20) = 0;
        }
        a = *(unsigned short *)*(int *)(a1 + 12);
        *(int *)(a1 + 16) = GlobalAlloc(8258, a * 2);
        *(int *)(a1 + 20) = GlobalLock(*(int *)(a1 + 16));
        for (p = 0; p < a; p++) {
            *(short *)(*(int *)(a1 + 20) + p * 2) = p;
        }
    }
    if (a5 && file_ask(a5, 0, 0)) {
        if (*(int *)(a1 + 32)) {
            GlobalUnlock(*(int *)(a1 + 32));
            GlobalFree(*(int *)(a1 + 32));
            *(int *)(a1 + 32) = 0;
            *(int *)(a1 + 36) = 0;
        }
        file_load_ask(a5, a1 + 32);
        *(int *)(a1 + 36) = GlobalLock(*(int *)(a1 + 32));
        path_set_ext(a5, "c16");
        pal_load_file(a5);
        if (*(int *)(a1 + 40)) {
            GlobalUnlock(*(int *)(a1 + 40));
            GlobalFree(*(int *)(a1 + 40));
            *(int *)(a1 + 40) = 0;
            *(int *)(a1 + 44) = 0;
        }
        a = *(unsigned short *)*(int *)(a1 + 36);
        a++;
        *(int *)(a1 + 40) = GlobalAlloc(8258, a * 2);
        *(int *)(a1 + 44) = GlobalLock(*(int *)(a1 + 40));
        for (p = 0; p < a; p++) {
            *(short *)(*(int *)(a1 + 44) + p * 2) = p;
        }
    }
}

// FUNCTION 0x4120DE
int scene_free(int a1)
{
    if (*(int *)a1) {
        GlobalUnlock(*(int *)a1);
        GlobalFree(*(int *)a1);
        *(int *)a1 = 0;
        *(int *)(a1 + 4) = 0;
    }
    if (*(int *)(a1 + 8)) {
        GlobalUnlock(*(int *)(a1 + 8));
        GlobalFree(*(int *)(a1 + 8));
        *(int *)(a1 + 8) = 0;
        *(int *)(a1 + 12) = 0;
    }
    if (*(int *)(a1 + 16)) {
        GlobalUnlock(*(int *)(a1 + 16));
        GlobalFree(*(int *)(a1 + 16));
        *(int *)(a1 + 16) = 0;
        *(int *)(a1 + 20) = 0;
    }
    if (*(int *)(a1 + 24)) {
        GlobalUnlock(*(int *)(a1 + 24));
        GlobalFree(*(int *)(a1 + 24));
        *(int *)(a1 + 24) = 0;
        *(int *)(a1 + 28) = 0;
    }
    if (*(int *)(a1 + 32)) {
        GlobalUnlock(*(int *)(a1 + 32));
        GlobalFree(*(int *)(a1 + 32));
        *(int *)(a1 + 32) = 0;
        *(int *)(a1 + 36) = 0;
    }
    if (*(int *)(a1 + 40)) {
        GlobalUnlock(*(int *)(a1 + 40));
        GlobalFree(*(int *)(a1 + 40));
        *(int *)(a1 + 40) = 0;
        *(int *)(a1 + 44) = 0;
    }
    if (*(int *)(a1 + 48)) {
        GlobalUnlock(*(int *)(a1 + 48));
        GlobalFree(*(int *)(a1 + 48));
        *(int *)(a1 + 48) = 0;
        *(int *)(a1 + 52) = 0;
    }
}

// FUNCTION 0x412282
int sprite_init(int a1)
{
    *(int *)a1 = 0;
    *(int *)(a1 + 4) = 0;
    *(int *)(a1 + 8) = 0;
    *(int *)(a1 + 12) = 0;
}

// FUNCTION 0x4122B4
int sprite_load(int a1, int a2, int a3)
{
    if (a2 && file_ask(a2, 0, 0)) {
        if (*(int *)a1) {
            GlobalUnlock(*(int *)a1);
            GlobalFree(*(int *)a1);
            *(int *)a1 = 0;
            *(int *)(a1 + 4) = 0;
        }
        file_load_ask(a2, a1);
        *(int *)(a1 + 4) = GlobalLock(*(int *)a1);
    }
    if (a3 && file_ask(a3, 0, 0)) {
        if (*(int *)(a1 + 8)) {
            GlobalUnlock(*(int *)(a1 + 8));
            GlobalFree(*(int *)(a1 + 8));
            *(int *)(a1 + 8) = 0;
            *(int *)(a1 + 12) = 0;
        }
        file_load_ask(a3, a1 + 8);
        *(int *)(a1 + 12) = GlobalLock(*(int *)(a1 + 8));
        path_set_ext(a3, "c16");
        pal_load_file(a3);
    }
}

// FUNCTION 0x4123DA
int sprite_free(int a1)
{
    if (*(int *)a1) {
        GlobalUnlock(*(int *)a1);
        GlobalFree(*(int *)a1);
        *(int *)a1 = 0;
        *(int *)(a1 + 4) = 0;
    }
    if (*(int *)(a1 + 8)) {
        GlobalUnlock(*(int *)(a1 + 8));
        GlobalFree(*(int *)(a1 + 8));
        *(int *)(a1 + 8) = 0;
        *(int *)(a1 + 12) = 0;
    }
}

// FUNCTION 0x412457
int chip_animate(int a1, int a2)
{
    int p;
    int a;

    if (a2) {
        a = *(int *)(a1 + 4);
        if ((unsigned)(GetTickCount() - a) > *(unsigned short *)(a1 + 2)) {
            p = a1 + 14;
            *(short *)(a1 + 10) = *(unsigned short *)(a1 + 10) + 1;
            if (*(unsigned short *)(a1 + 10) >= *(unsigned short *)(a1 + 12)) {
                *(short *)(a1 + 10) = 0;
            }
            *(short *)(a2 + *(unsigned short *)a1 * 2) = *(short *)(p + *(unsigned short *)(a1 + 10) * 2);
            *(int *)(a1 + 4) = GetTickCount();
            return 1;
        }
    }
    return 0;
}

// FUNCTION 0x41250B
int map_paste(int a1, int a2, int a3, int a4)
{
    int p;
    int a;
    int b;
    int c;
    int d;

    if (a4) {
        a1 += 2;
        d = *(unsigned short *)a1;
        a1 += 2;
        a = *(unsigned short *)a1;
        a1 += 2;
        p = a4;
        b = *(unsigned short *)p;
        p += 2;
        c = *(unsigned short *)p;
        p += 2;
        map_copy(d, a, a1, 0, 0, d, a, p, a2, a3, b, c);
    }
}

// FUNCTION 0x41259D
int map_copy(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12)
{
    int p;

    if (a4 < 0 || (a6 <= a4 || (a5 < 0 || (a7 <= a5 || (a9 < 0 || (a11 <= a9 || (a10 < 0 || a12 <= a10))))))) {
        return;
    }
    if (!a3 || !a8) {
        return;
    }
    p = a6 - a4;
    if (p < a1) {
        a1 = p;
    }
    p = a7 - a5;
    if (p < a2) {
        a2 = p;
    }
    p = a11 - a9;
    if (p < a1) {
        a1 = p;
    }
    p = a12 - a10;
    if (p < a2) {
        a2 = p;
    }
    if (a1 <= 0 || a2 <= 0) {
        return;
    }
    a3 += (a6 * a5 + a4) * 2;
    a8 += (a11 * a10 + a9) * 2;
    __asm {
            mov esi, dword ptr a3
            mov edi, dword ptr a8
            mov ebx, dword ptr a6
            mov edx, dword ptr a11
            shl ebx, 1
            shl edx, 1
            mov ecx, dword ptr a2
        A_4126d4:
            push esi
            push edi
            push ecx
            mov ecx, dword ptr a1
        A_4126da:
            mov ax, word ptr [esi]
            mov word ptr [edi], ax
            add esi, 2
            add edi, 2
            loop A_4126da
            pop ecx
            pop edi
            add edi, edx
            pop esi
            add esi, ebx
            loop A_4126d4
    }
}

extern int pad5, pad6, pad7, pad8, pad9, pad10, pad11, pad12, pad13;     // moves the symbols that follow in the compiler's memory
// FUNCTION 0x4126F6
int map_draw(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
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
    p = g_screen_w - 1;
    c = g_screen_h - 1;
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
    P = g_screen;
    P += g_screen_w * a4 + a3;
    e >>= 4;
    m >>= 4;
    a5 += (a2 * e + a1) * 2;
    __asm {
            mov ebx, dword ptr a5
            mov edi, dword ptr P
            mov ecx, dword ptr k
            mov edx, dword ptr g_screen_w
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
            mov eax, dword ptr g_screen_w
            shl eax, 4
            add edi, eax
            jmp A_412cd3
        A_412cc7:
            mov eax, dword ptr g_screen_w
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

// FUNCTION 0x412D0C
int map_draw_key(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    int u;
    int t;
    int l;
    int j;
    int e;
    int n;
    int m;
    int s;
    int P;
    int c;
    int q;
    int v;
    int o;
    int f;
    int a;
    int r;
    int d;
    int p;
    int k;
    int h;
    int i;
    int g;
    int b;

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
    p = g_screen_w - 1;
    c = g_screen_h - 1;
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
    P = g_screen;
    P += g_screen_w * a4 + a3;
    e >>= 4;
    m >>= 4;
    a5 += (a2 * e + a1) * 2;
    __asm {
            mov ebx, dword ptr a5
            mov edi, dword ptr P
            mov ecx, dword ptr k
            mov edx, dword ptr g_screen_w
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
            mov eax, dword ptr g_screen_w
            shl eax, 4
            add edi, eax
            jmp A_4133f1
        A_4133e5:
            mov eax, dword ptr g_screen_w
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

extern int pad14, pad15, pad16;     // moves the symbols that follow in the compiler's memory
// FUNCTION 0x41342A
int spr_draw(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16)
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
    P = g_screen_w - 1;
    d = g_screen_h - 1;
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
    a = g_screen;
    a += g_screen_w * a10 + a9;
    p >>= 4;
    B >>= 4;
    a3 += (a2 * p + a1) * 2;
    __asm {
            mov ebx, dword ptr a3
            mov edi, dword ptr a
            mov ecx, dword ptr m
            mov edx, dword ptr g_screen_w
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
            mov ebx, offset g_chip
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
            mov ebx, offset g_chip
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
            mov ebx, offset g_chip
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
            mov ebx, offset g_chip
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
            mov ebx, offset g_chip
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
            mov ebx, offset g_chip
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
            mov ecx, dword ptr ds:g_chip_quarter[edi]
            mov edx, dword ptr ds:x[edi]
            mov eax, dword ptr ds:u[edi]
            mov ebx, offset g_chip_mask
            add ebx, ecx
            mov edi, offset g_chip_tmp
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
            mov esi, offset g_chip_mask
            mov edi, offset g_chip_tmp
            shl ecx, 5
            add esi, ecx
            add esi, ebx
            add edi, ecx
            add edi, ebx
            mov ebx, offset g_chip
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
            mov esi, offset g_chip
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
            mov eax, dword ptr g_screen_w
            shl eax, 4
            add edi, eax
            mov eax, 0x10
            add dword ptr a8, eax
            jmp A_4147a8
        A_414792:
            mov eax, dword ptr g_screen_w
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

// FUNCTION 0x4147E4
int map_draw_numbered(int a1, int a2, int a3, int a4, int a5, int a6, unsigned char a7, unsigned char a8, int a9)
{
    int P;
    int r;
    int v;
    unsigned char b;
    int s;
    int c;
    int u;
    int m;
    int e;
    int t;
    int i;
    int n;
    int q;
    int d;
    int k;
    int o;
    int h;
    int g;
    int l;
    int j;
    int p;
    int a;
    int f;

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
    p = g_screen_w - 1;
    s = g_screen_h - 1;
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
    P = g_screen;
    P += g_screen_w * a4 + a3;
    u >>= 4;
    m >>= 4;
    a5 += (a2 * u + a1) * 2;
    __asm {
            mov ebx, dword ptr a5
            mov edi, dword ptr P
            mov ecx, dword ptr k
            mov edx, dword ptr g_screen_w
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
            mov ebx, offset g_chip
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
            mov eax, offset g_chip
            push eax
            xor eax, eax
            mov al, byte ptr b
            push eax
            call chip_draw_number
            add esp, 0xc
            pop edx
            mov esi, offset g_chip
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
            mov eax, dword ptr g_screen_w
            shl eax, 4
            add edi, eax
            jmp A_414f3a
        A_414f2e:
            mov eax, dword ptr g_screen_w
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

// FUNCTION 0x414F73
int chip_draw_number(int a1, int a2, int a3)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e[1];

    if (a1 <= 999) {
        e[0] = a1 / 100;
        p = a1 % 100;
        d = p / 10;
        c = a1 % 10;
        if (e[0]) {
            b = 0;
        } else if (d) {
            b = 1;
        } else {
            b = 2;
        }
    } else {
        e[0] = 10;
        d = 10;
        c = 10;
        b = 0;
    }
    for (a = b; a < 3; a++) {
        chip_draw_digit((int)g_digit + e[a] * 40, g_digit_pos[a] + a2, a3);
    }
}

// FUNCTION 0x415063
int chip_draw_digit(int a1, int a2, unsigned char a3)
{
    __asm {
            mov esi, dword ptr a1
            mov edi, dword ptr a2
            xor eax, eax
            mov al, byte ptr a3
            mov ebx, 0xc
            mov ecx, 0xa
        A_41507e:
            mov edx, ecx
            mov ecx, 4
        A_415085:
            cmp byte ptr [esi], ah
            je A_41508f
            mov byte ptr [edi], al
        A_41508f:
            inc esi
            inc edi
            loop A_415085
            add edi, ebx
            mov ecx, edx
            loop A_41507e
    }
}

// FUNCTION 0x41509E
int map_draw_small(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
    int m;
    int r;
    int w;
    int v;
    int b;
    int q;
    int y;
    int x;
    int i;
    int z;
    int K;
    int g;
    int u;
    int h;
    int t;
    int a;
    int s;
    int d;
    int L;
    int f;
    int l;
    int o;
    int P;
    int j;
    int n;
    int p;
    int c;
    int k;
    int e;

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
    P = g_screen_w - 1;
    t = g_screen_h - 1;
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
    a = g_screen;
    a += g_screen_w * a4 + a3;
    w >>= 4;
    L >>= 4;
    a5 += (a2 * w + a1) * 2;
    __asm {
            mov ebx, dword ptr a5
            mov edi, dword ptr a
            mov ecx, dword ptr K
            mov edx, dword ptr g_screen_w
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
            mov eax, dword ptr g_screen_w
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

extern int pad17, pad18, pad19, pad20, pad21;     // moves the symbols that follow in the compiler's memory
// FUNCTION 0x415710
int map_draw_small_key(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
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
    P = g_screen_w - 1;
    t = g_screen_h - 1;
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
    a = g_screen;
    a += g_screen_w * a4 + a3;
    w >>= 4;
    L >>= 4;
    a5 += (w * a2 + a1) * 2;
    __asm {
            mov ebx, dword ptr a5
            mov edi, dword ptr a
            mov ecx, dword ptr K
            mov edx, dword ptr g_screen_w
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
            mov eax, dword ptr g_screen_w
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
