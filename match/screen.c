#include <windows.h>

extern int pad0, pad1, pad2, pad3;     // moves the symbols that follow in the compiler's memory

int file_save();
int mem_copy();
int timer_passed();
int timer_start();

extern unsigned char g_clear_color;
extern unsigned g_screen;
extern int g_screen_w;
extern int g_screen_h;
extern int g_no_flip;
extern int g_dib;
extern int g_dib_buf;
extern int g_text_dc;
extern int g_dib_rgb;
extern int g_dib_rgb_buf;
extern char g_pal[];
extern char g_pal_g[];
extern char g_pal_b[];
extern int g_show_time;
extern int g_client_w;
extern int g_client_h;
extern char g_pal_org[];
extern char g_pal_org_g[];
extern char g_pal_org_b[];
extern unsigned g_screen_copy;
extern int g_screen_copy_mem;

// FUNCTION 0x423BD0
int screen_clear(void)
{
    int p;
    int a;
    int b;

    p = g_clear_color;
    p <<= 8;
    p |= g_clear_color;
    p <<= 8;
    p |= g_clear_color;
    p <<= 8;
    p |= g_clear_color;
    a = g_screen;
    b = g_screen_h * g_screen_w;
    b >>= 2;
    __asm {
            pushf
            cld
            mov edi, dword ptr a
            mov eax, dword ptr p
            mov ecx, dword ptr b
        A_423c34:
            stosd
            loop A_423c34
            popf
    }
}

// FUNCTION 0x423C3E
int screen_flip_rows(void)
{
    int p;
    int a;
    int b;
    int c;

    if (g_no_flip == 1) {
        return;
    }
    p = g_screen;
    a = (g_screen_h - 1) * g_screen_w;
    b = g_screen_w >> 2;
    c = g_screen_h >> 1;
    __asm {
            mov esi, dword ptr p
            mov edi, esi
            add edi, dword ptr a
            mov ecx, dword ptr c
        A_423c92:
            mov edx, ecx
            mov ecx, dword ptr b
            push esi
            push edi
        A_423c99:
            mov eax, dword ptr [esi]
            mov ebx, dword ptr ds:[edi]
            mov dword ptr [esi], ebx
            mov dword ptr ds:[edi], eax
            add esi, 4
            add edi, 4
            loop A_423c99
            pop edi
            sub edi, dword ptr g_screen_w
            pop esi
            add esi, dword ptr g_screen_w
            mov ecx, edx
            loop A_423c92
    }
}

extern int pad4, pad5, pad6, pad7, pad8, pad9, pad10, pad11;     // moves the symbols that follow in the compiler's memory
// FUNCTION 0x423CC2
int screen_put(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11)
{
    int f;
    int p;
    int a;
    int b;
    int c;
    int e;
    char g;
    char h;
    int i;
    int j;
    int d;
    int k;

    if (a2 <= 0) {
        return 1;
    }
    if (a3 <= 0) {
        return 1;
    }
    a6 -= a4;
    a4 = 0;
    a7 -= a5;
    a5 = 0;
    if (g_screen_w <= a6) {
        return 1;
    }
    if (g_screen_h <= a7) {
        return 1;
    }
    if (a6 < 0) {
        e = -a6;
        i = a2 - e;
        if (i <= 0) {
            return 1;
        }
        a = 0;
    } else {
        e = 0;
        i = a2;
        a = a6;
    }
    d = g_screen_w - a;
    if (d < i) {
        i = d;
    }
    if (a7 < 0) {
        f = -a7;
        j = a3 - f;
        if (j <= 0) {
            return 1;
        }
        c = 0;
    } else {
        f = 0;
        j = a3;
        c = a7;
    }
    d = g_screen_h - c;
    if (d < j) {
        j = d;
    }
    a1 += f * a2 + e;
    b = g_screen;
    b += g_screen_w * c + a;
    if (!a8 && ((!a9 || a10 == -1) && a11 == -1)) {
        __asm {
                mov ebx, dword ptr b
                mov esi, dword ptr a1
                mov ecx, dword ptr j
            A_423e72:
                push ecx
                mov edx, ebx
                mov edi, esi
                mov ecx, dword ptr i
                shr ecx, 2
                cmp ecx, 0
                je A_423e92
            A_423e86:
                mov eax, dword ptr [esi]
                mov dword ptr [ebx], eax
                add esi, 4
                add ebx, 4
                loop A_423e86
            A_423e92:
                mov ecx, dword ptr i
                and ecx, 3
                cmp ecx, 0
                je A_423ea9
            A_423ea1:
                mov al, byte ptr [esi]
                mov byte ptr [ebx], al
                inc esi
                inc ebx
                loop A_423ea1
            A_423ea9:
                mov ebx, edx
                mov esi, edi
                add ebx, dword ptr g_screen_w
                add esi, dword ptr a2
                pop ecx
                loop A_423e72
        }
        return;
    }
    if (a8 == 1 && ((!a9 || a10 == -1) && a11 == -1)) {
        __asm {
                mov ebx, dword ptr b
                mov esi, dword ptr a1
                mov ecx, dword ptr j
            A_423eef:
                push ecx
                mov edx, ebx
                mov edi, esi
                mov ecx, dword ptr i
            A_423ef7:
                mov al, byte ptr [esi]
                cmp al, 0
                je A_423f03
                mov byte ptr [ebx], al
            A_423f03:
                inc esi
                inc ebx
                loop A_423ef7
                mov ebx, edx
                mov esi, edi
                add ebx, dword ptr g_screen_w
                add esi, dword ptr a2
                pop ecx
                loop A_423eef
        }
        return;
    }
    if (!a8 && ((!a9 || a10 == -1) && a11 > 0)) {
        __asm {
                mov ebx, dword ptr b
                mov esi, dword ptr a1
                mov eax, dword ptr a11
                shl eax, 8
                and eax, dword ptr a11
                shl eax, 8
                and eax, dword ptr a11
                shl eax, 8
                and eax, dword ptr a11
                mov ecx, dword ptr j
            A_423f62:
                push ecx
                mov edx, ebx
                mov ecx, dword ptr i
                shr ecx, 2
                cmp ecx, 0
                je A_423f7b
            A_423f74:
                mov dword ptr [ebx], eax
                add ebx, 4
                loop A_423f74
            A_423f7b:
                mov ecx, dword ptr i
                and ecx, 3
                cmp ecx, 0
                je A_423f8f
            A_423f8a:
                mov byte ptr [ebx], al
                inc ebx
                loop A_423f8a
            A_423f8f:
                mov ebx, edx
                add ebx, dword ptr g_screen_w
                pop ecx
                loop A_423f62
        }
        return;
    }
    if (a8 == 1 && ((!a9 || a10 == -1) && a11 > 0)) {
        g = *(char *)&a11;
        __asm {
                mov ebx, dword ptr b
                mov esi, dword ptr a1
                mov ah, byte ptr g
                mov ecx, dword ptr j
            A_423fd9:
                push ecx
                mov edx, ebx
                mov edi, esi
                mov ecx, dword ptr i
            A_423fe1:
                mov al, byte ptr [esi]
                cmp al, 0
                je A_423fed
                mov byte ptr [ebx], ah
            A_423fed:
                inc esi
                inc ebx
                loop A_423fe1
                mov ebx, edx
                mov esi, edi
                add ebx, dword ptr g_screen_w
                add esi, dword ptr a2
                pop ecx
                loop A_423fd9
        }
        return;
    }
    if (!a8 && (a9 && (a10 != -1 && a11 == -1))) {
        h = *(char *)&a10;
        k = a & 15;
        p = c & 15;
        __asm {
                mov ebx, dword ptr b
                mov esi, dword ptr a1
                mov ah, byte ptr h
                mov ecx, dword ptr j
            A_424052:
                push ecx
                push ebx
                push esi
                mov edi, dword ptr a9
                mov edx, dword ptr k
                mov ecx, dword ptr p
                cmp ecx, 0
                je A_42406c
            A_424067:
                add edi, 0x10
                loop A_424067
            A_42406c:
                mov ecx, dword ptr i
            A_42406f:
                push edi
                add edi, edx
                mov al, byte ptr [edi]
                cmp al, 0
                je A_424087
                cmp ah, 0
                je A_42408b
                mov byte ptr [ebx], ah
            A_424087:
                mov al, byte ptr [esi]
                mov byte ptr [ebx], al
            A_42408b:
                inc esi
                inc ebx
                inc edx
                and edx, 0xf
                pop edi
                loop A_42406f
                inc dword ptr p
                and dword ptr p, 0xf
                pop esi
                pop ebx
                add ebx, dword ptr g_screen_w
                add esi, dword ptr a2
                pop ecx
                loop A_424052
        }
        return;
    }
    if (a8 == 1 && (a9 && (a10 != -1 && a11 == -1))) {
        h = *(char *)&a10;
        k = a & 15;
        p = c & 15;
        __asm {
                mov ebx, dword ptr b
                mov esi, dword ptr a1
                mov ah, byte ptr h
                mov ecx, dword ptr j
            A_4240fa:
                push ecx
                push ebx
                push esi
                mov edi, dword ptr a9
                mov edx, dword ptr k
                mov ecx, dword ptr p
                cmp ecx, 0
                je A_424114
            A_42410f:
                add edi, 0x10
                loop A_42410f
            A_424114:
                mov ecx, dword ptr i
            A_424117:
                push edi
                add edi, edx
                mov al, byte ptr [edi]
                cmp al, 0
                je A_42412f
                cmp ah, 0
                je A_42413b
                mov byte ptr [ebx], ah
            A_42412f:
                mov al, byte ptr [esi]
                cmp al, 0
                je A_42413b
                mov byte ptr [ebx], al
            A_42413b:
                inc esi
                inc ebx
                inc edx
                and edx, 0xf
                pop edi
                loop A_424117
                inc dword ptr p
                and dword ptr p, 0xf
                pop esi
                pop ebx
                add ebx, dword ptr g_screen_w
                add esi, dword ptr a2
                pop ecx
                loop A_4240fa
        }
        return;
    }
    if (!a8 && (a9 && (a10 != -1 && (a11 != -1 && (a10 || a11))))) {
        h = *(char *)&a10;
        g = *(char *)&a11;
        k = a & 15;
        p = c & 15;
        __asm {
                mov ebx, dword ptr b
                mov esi, dword ptr a1
                mov ah, byte ptr h
                mov ecx, dword ptr j
            A_4241c4:
                push ecx
                push ebx
                push esi
                mov edi, dword ptr a9
                mov edx, dword ptr k
                mov ecx, dword ptr p
                cmp ecx, 0
                je A_4241de
            A_4241d9:
                add edi, 0x10
                loop A_4241d9
            A_4241de:
                mov ecx, dword ptr i
            A_4241e1:
                push edi
                add edi, edx
                mov al, byte ptr [edi]
                cmp al, 0
                je A_4241f9
                cmp ah, 0
                je A_424206
                mov byte ptr [ebx], ah
            A_4241f9:
                mov al, byte ptr g
                cmp al, 0
                je A_424206
                mov byte ptr [ebx], al
            A_424206:
                inc esi
                inc ebx
                inc edx
                and edx, 0xf
                pop edi
                loop A_4241e1
                inc dword ptr p
                and dword ptr p, 0xf
                pop esi
                pop ebx
                add ebx, dword ptr g_screen_w
                add esi, dword ptr a2
                pop ecx
                loop A_4241c4
        }
        return;
    }
    if (!a8 && (a9 && (a10 != -1 && (a11 != -1 && (a10 || a11))))) {
        h = *(char *)&a10;
        g = *(char *)&a11;
        k = a & 15;
        p = c & 15;
        __asm {
                mov ebx, dword ptr b
                mov esi, dword ptr a1
                mov ah, byte ptr h
                mov ecx, dword ptr j
            A_42428f:
                push ecx
                push ebx
                push esi
                mov edi, dword ptr a9
                mov edx, dword ptr k
                mov ecx, dword ptr p
                cmp ecx, 0
                je A_4242a9
            A_4242a4:
                add edi, 0x10
                loop A_4242a4
            A_4242a9:
                mov ecx, dword ptr i
            A_4242ac:
                push edi
                add edi, edx
                mov al, byte ptr [edi]
                cmp al, 0
                je A_4242c4
                cmp ah, 0
                je A_4242db
                mov byte ptr [ebx], ah
            A_4242c4:
                mov al, byte ptr [esi]
                cmp al, 0
                je A_4242db
                mov al, byte ptr g
                cmp al, 0
                je A_4242db
                mov byte ptr [ebx], al
            A_4242db:
                inc esi
                inc ebx
                inc edx
                and edx, 0xf
                pop edi
                loop A_4242ac
                inc dword ptr p
                and dword ptr p, 0xf
                pop esi
                pop ebx
                add ebx, dword ptr g_screen_w
                add esi, dword ptr a2
                pop ecx
                loop A_42428f
        }
    }
}

extern int pad12, pad13, pad14, pad15, pad16, pad17, pad18, pad19, pad20;     // moves the symbols that follow in the compiler's memory
// FUNCTION 0x4242FE
int screen_put_raw(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int g;

    if (a6 <= 0) {
        return 1;
    }
    if (a7 <= 0) {
        return 1;
    }
    a1 -= a3;
    a3 = 0;
    a2 -= a4;
    a4 = 0;
    if (g_screen_w <= a1) {
        return 1;
    }
    if (g_screen_h <= a2) {
        return 1;
    }
    if (a1 < 0) {
        d = -a1;
        f = a6 + a1;
        if (f <= 0) {
            return 1;
        }
        p = 0;
    } else {
        d = 0;
        f = a6;
        p = a1;
    }
    c = g_screen_w - p;
    if (f > c) {
        f = c;
    }
    if (a2 < 0) {
        e = -a2;
        g = a7 + a2;
        if (g <= 0) {
            return 1;
        }
        b = 0;
    } else {
        e = 0;
        g = a7;
        b = a2;
    }
    c = g_screen_h - b;
    if (g > c) {
        g = c;
    }
    a5 += e * a6 + d;
    a = g_screen;
    a += g_screen_w * b + p;
    __asm {
            mov ebx, dword ptr a
            mov esi, dword ptr a5
            mov ecx, dword ptr g
        A_424486:
            push ecx
            mov edx, ebx
            mov edi, esi
            mov ecx, dword ptr f
        A_42448e:
            mov al, byte ptr [esi]
            mov byte ptr [ebx], al
            inc esi
            inc ebx
            loop A_42448e
            mov ebx, edx
            mov esi, edi
            add ebx, dword ptr g_screen_w
            add esi, dword ptr a6
            pop ecx
            loop A_424486
    }
}

// FUNCTION 0x4244AB
int screen_put_image(int a1, int a2, int a3, int a4, int a5)
{
    int p;
    int a;
    int b;
    int e;
    int f;
    int c;
    int g;
    int h;
    int i;
    int j;
    int d;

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
    if (a1 >= g_screen_w) {
        return 1;
    }
    if (a2 >= g_screen_h) {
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
    d = g_screen_w - p;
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
    d = g_screen_h - b;
    if (d < j) {
        j = d;
    }
    a5 += c * f + e;
    a = g_screen;
    a += g_screen_w * b + p;
    __asm {
            mov ebx, dword ptr a
            mov esi, dword ptr a5
            mov ecx, dword ptr j
        A_424652:
            push ecx
            mov edx, ebx
            mov edi, esi
            mov ecx, dword ptr h
        A_42465a:
            mov al, byte ptr [esi]
            mov byte ptr [ebx], al
            inc esi
            inc ebx
            loop A_42465a
            mov ebx, edx
            mov esi, edi
            add ebx, dword ptr g_screen_w
            add esi, dword ptr c
            pop ecx
            loop A_424652
    }
}

// FUNCTION 0x424677
int screen_put_glyph(int a1, int a2, int a3, int a4, int a5, char a6)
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
    if (g_screen_w <= a1) {
        return 1;
    }
    if (g_screen_h <= a2) {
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
    d = g_screen_w - p;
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
    d = g_screen_h - b;
    if (d < j) {
        j = d;
    }
    a5 += c * f + e;
    a = g_screen;
    a += g_screen_w * b + p;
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
            add ebx, dword ptr g_screen_w
            add esi, dword ptr c
            pop ecx
            loop A_424823
    }
}

// FUNCTION 0x424850
int screen_put_layer(int a1, int a2, int a3, int a4, int a5)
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
    if (g_screen_w <= a1) {
        return 1;
    }
    if (g_screen_h <= a2) {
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
    d = g_screen_w - p;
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
    d = g_screen_h - b;
    if (d < j) {
        j = d;
    }
    a5 += c * f + e;
    a = g_screen;
    a += g_screen_w * b + p;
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
            add ebx, dword ptr g_screen_w
            add esi, dword ptr c
            pop ecx
            loop A_4249f9
    }
}

extern int pad21, pad22;     // moves the symbols that follow in the compiler's memory
// FUNCTION 0x424A26
int screen_init_dib(void)
{
    int p;
    int a;
    int b;
    int c;

    a = (int)&g_dib_buf;
    p = a + 40;
    g_dib = a;
    c = 0 - g_screen_w & 3;
    *(int *)a = 40;
    *(int *)(a + 4) = g_screen_w;
    *(int *)(a + 8) = g_screen_h;
    *(short *)(a + 12) = 1;
    *(short *)(a + 14) = 8;
    *(int *)(a + 16) = 0;
    *(int *)(a + 20) = (g_screen_w + c) * g_screen_h;
    *(int *)(a + 24) = 0;
    *(int *)(a + 28) = 0;
    *(int *)(a + 32) = 0;
    *(int *)(a + 36) = 0;
    *(short *)p = 0;
    p += 2;
    for (b = 0; b < 255; b++) {
        *(short *)p = b;
        p += 2;
    }
    SetStretchBltMode(g_text_dc, 3);
}

// FUNCTION 0x424B1A
int screen_init_dib_rgb(void)
{
    int p;
    int a;
    int b;
    int c;

    b = (int)&g_dib_rgb_buf;
    p = b + 40;
    g_dib_rgb = b;
    c = 0 - g_screen_w & 3;
    *(int *)b = 40;
    *(int *)(b + 4) = g_screen_w;
    *(int *)(b + 8) = g_screen_h;
    *(short *)(b + 12) = 1;
    *(short *)(b + 14) = 8;
    *(int *)(b + 16) = 0;
    *(int *)(b + 20) = (g_screen_w + c) * g_screen_h;
    *(int *)(b + 24) = 0;
    *(int *)(b + 28) = 0;
    *(int *)(b + 32) = 0;
    *(int *)(b + 36) = 0;
    for (a = 0; a < 256; a++) {
        *(char *)p = g_pal_b[a * 4];
        *(char *)(p + 1) = g_pal_g[a * 4];
        *(char *)(p + 2) = g_pal[a * 4];
        *(char *)(p + 3) = 0;
        p += 4;
    }
}

// FUNCTION 0x424C21
int nop_424c21(void)
{
}

// FUNCTION 0x424C2C
int screen_show(void)
{
    while (1) {
        if (timer_passed(g_show_time, 40)) {
            break;
        }
    }
    StretchDIBits(g_text_dc, 0, 0, g_client_w, g_client_h, 0, 0, g_screen_w, g_screen_h, g_screen, g_dib, 1, 0xcc0020);
    timer_start((int)&g_show_time);
}

// FUNCTION 0x424CA5
int nop_424ca5(void)
{
    if (!g_no_flip) {
        return;
    }
}

extern int pad23, pad24, pad25, pad26, pad27, pad28, pad29, pad30, pad31, pad32, pad33, pad34, pad35, pad36, pad37;     // moves the symbols that follow in the compiler's memory
// FUNCTION 0x424CC2
int screen_save_bmp(char *a1)
{
    int n;
    HGLOBAL mem;
    int j, i;
    BITMAPFILEHEADER bf;
    char *data;
    BITMAPINFOHEADER ih;
    char *quad, *p;

    if (!((char *)g_screen)) {
        return;
    }
    screen_flip_rows();
    n = 0 - g_screen_w & 3;
    ih.biSize = sizeof ih;
    ih.biWidth = g_screen_w;
    ih.biHeight = g_screen_h;
    ih.biPlanes = 1;
    ih.biBitCount = 8;
    ih.biCompression = 0;
    ih.biSizeImage = (g_screen_w + n) * g_screen_h;
    ih.biXPelsPerMeter = 0;
    ih.biYPelsPerMeter = 0;
    ih.biClrUsed = 0;
    ih.biClrImportant = 0;
    bf.bfType = 0x4d42;                     // "BM"
    bf.bfOffBits = sizeof bf + sizeof ih + 256 * 4;
    bf.bfSize = ih.biSizeImage + bf.bfOffBits;
    bf.bfReserved1 = 0;
    bf.bfReserved2 = 0;
    mem = GlobalAlloc(GMEM_MOVEABLE | GMEM_DDESHARE | GMEM_ZEROINIT, bf.bfSize);
    p = GlobalLock(mem);
    mem_copy(p, &bf, sizeof bf);
    p += sizeof bf;
    mem_copy(p, &ih, sizeof ih);
    p += sizeof ih;
    quad = p;
    quad += 4;
    for (i = 0; i < 255; i++) {
        quad[2] = g_pal_org[i * 4];
        quad[1] = g_pal_org_g[i * 4];
        quad[0] = g_pal_org_b[i * 4];
        quad += 4;
    }
    p = quad;
    data = ((char *)g_screen) + (g_screen_h - 1) * g_screen_w;
    for (i = 0; i < g_screen_h; i++) {
        for (j = 0; j < g_screen_w; j++) {
            *p = *data;
            data++;
            p++;
        }
        p += n;
        data -= g_screen_w * 2;
    }
    GlobalUnlock(mem);
    p = GlobalLock(mem);
    file_save(a1, p, bf.bfSize, 1);
    GlobalUnlock(mem);
    GlobalFree(mem);
}

// FUNCTION 0x424EE2
int screen_copy_alloc(void)
{
    if (!g_screen_copy) {
        g_screen_copy_mem = GlobalAlloc(8258, g_screen_h * g_screen_w);
        g_screen_copy = GlobalLock(g_screen_copy_mem);
    }
}

// FUNCTION 0x424F28
int screen_copy_free(void)
{
    if (g_screen_copy_mem) {
        GlobalUnlock(g_screen_copy_mem);
        GlobalFree(g_screen_copy_mem);
        g_screen_copy_mem = 0;
        g_screen_copy = 0;
    }
}

// FUNCTION 0x424F6C
int screen_copy(void)
{
    mem_copy(g_screen_copy, g_screen, g_screen_h * g_screen_w);
}

// FUNCTION 0x424F98
int screen_zoom(int a1, int a2, int a3)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int g;
    int h;
    int i;

    if ((unsigned)a2 < 0 || ((unsigned)g_screen_w <= a2 || ((unsigned)a3 < 0 || (unsigned)g_screen_h <= a3))) {
        return;
    }
    if (!g_screen || !g_screen_copy) {
        return;
    }
    i = a2 + 1;
    g = g_screen_w - a2;
    d = a3 + 1;
    b = g_screen_h - a3;
    if ((unsigned)a1 >= 100) {
        a1 = 99;
    }
    f = i - (unsigned)(i * a1) / 100;
    e = g - (unsigned)(g * a1) / 100;
    a = d - (unsigned)(d * a1) / 100;
    h = b - (unsigned)(b * a1) / 100;
    p = g_screen_w * a3 + a2 + g_screen;
    c = g_screen_w * a3 + a2 + g_screen_copy;
    __asm {
            mov ecx, dword ptr b
            mov esi, dword ptr c
            mov edi, dword ptr p
            xor edx, edx
        A_4250c1:
            push ecx
            push esi
            push edi
            push edx
            mov edx, dword ptr g
            mov ecx, edx
            xor ebx, ebx
        A_4250cc:
            mov al, byte ptr [esi]
            mov byte ptr [edi], al
            inc edi
            add ebx, dword ptr e
            cmp ebx, edx
            jl A_4250df
            sub ebx, edx
            inc esi
        A_4250df:
            loop A_4250cc
            pop edx
            pop edi
            add edi, dword ptr g_screen_w
            pop esi
            add edx, dword ptr h
            cmp edx, dword ptr b
            jl A_4250ff
            sub edx, dword ptr b
            add esi, dword ptr g_screen_w
        A_4250ff:
            pop ecx
            loop A_4250c1
    }
    __asm {
            mov ecx, dword ptr d
            mov esi, dword ptr c
            mov edi, dword ptr p
            xor edx, edx
        A_42510d:
            push ecx
            push esi
            push edi
            push edx
            mov edx, dword ptr g
            mov ecx, edx
            xor ebx, ebx
        A_425118:
            mov al, byte ptr [esi]
            mov byte ptr [edi], al
            inc edi
            add ebx, dword ptr e
            cmp ebx, edx
            jl A_42512b
            sub ebx, edx
            inc esi
        A_42512b:
            loop A_425118
            pop edx
            pop edi
            sub edi, dword ptr g_screen_w
            pop esi
            add edx, dword ptr a
            cmp edx, dword ptr d
            jl A_42514b
            sub edx, dword ptr d
            sub esi, dword ptr g_screen_w
        A_42514b:
            pop ecx
            loop A_42510d
    }
    __asm {
            mov ecx, dword ptr b
            mov esi, dword ptr c
            mov edi, dword ptr p
            xor edx, edx
        A_425159:
            push ecx
            push esi
            push edi
            push edx
            mov edx, dword ptr i
            mov ecx, edx
            xor ebx, ebx
        A_425164:
            mov al, byte ptr [esi]
            mov byte ptr [edi], al
            dec edi
            add ebx, dword ptr f
            cmp ebx, edx
            jl A_425177
            sub ebx, edx
            dec esi
        A_425177:
            loop A_425164
            pop edx
            pop edi
            add edi, dword ptr g_screen_w
            pop esi
            add edx, dword ptr h
            cmp edx, dword ptr b
            jl A_425197
            sub edx, dword ptr b
            add esi, dword ptr g_screen_w
        A_425197:
            pop ecx
            loop A_425159
    }
    __asm {
            mov ecx, dword ptr d
            mov esi, dword ptr c
            mov edi, dword ptr p
            xor edx, edx
        A_4251a5:
            push ecx
            push esi
            push edi
            push edx
            mov edx, dword ptr i
            mov ecx, edx
            xor ebx, ebx
        A_4251b0:
            mov al, byte ptr [esi]
            mov byte ptr [edi], al
            dec edi
            add ebx, dword ptr f
            cmp ebx, edx
            jl A_4251c3
            sub ebx, edx
            dec esi
        A_4251c3:
            loop A_4251b0
            pop edx
            pop edi
            sub edi, dword ptr g_screen_w
            pop esi
            add edx, dword ptr a
            cmp edx, dword ptr d
            jl A_4251e3
            sub edx, dword ptr d
            sub esi, dword ptr g_screen_w
        A_4251e3:
            pop ecx
            loop A_4251a5
    }
}

// FUNCTION 0x4251EB
int screen_zoom_smooth(int a1, int a2, int a3)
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

    if ((unsigned)a2 < 0 || ((unsigned)g_screen_w <= a2 || ((unsigned)a3 < 0 || (unsigned)g_screen_h <= a3))) {
        return;
    }
    if (!g_screen || !g_screen_copy) {
        return;
    }
    k = a2 + 1;
    i = g_screen_w - a2;
    e = a3 + 1;
    c = g_screen_h - a3;
    if ((unsigned)a1 >= 100) {
        a1 = 99;
    }
    h = k - (unsigned)(k * a1) / 100;
    f = i - (unsigned)(i * a1) / 100;
    b = e - (unsigned)(e * a1) / 100;
    j = c - (unsigned)(a1 * c) / 100;
    a = g_screen_w * a3 + a2 + g_screen;
    d = g_screen_w * a3 + a2 + g_screen_copy;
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
            add edi, dword ptr g_screen_w
            pop esi
            inc dword ptr p
            add edx, dword ptr j
            cmp edx, dword ptr c
            jl A_42537b
            sub edx, dword ptr c
            mov ecx, dword ptr p
        A_42536c:
            add esi, dword ptr g_screen_w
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
            sub edi, dword ptr g_screen_w
            pop esi
            inc dword ptr p
            add edx, dword ptr b
            cmp edx, dword ptr e
            jl A_4253f0
            sub edx, dword ptr e
            mov ecx, dword ptr p
        A_4253e1:
            sub esi, dword ptr g_screen_w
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
            add edi, dword ptr g_screen_w
            pop esi
            inc dword ptr p
            add edx, dword ptr j
            cmp edx, dword ptr c
            jl A_425465
            sub edx, dword ptr c
            mov ecx, dword ptr p
        A_425456:
            add esi, dword ptr g_screen_w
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
            sub edi, dword ptr g_screen_w
            pop esi
            inc dword ptr p
            add edx, dword ptr b
            cmp edx, dword ptr e
            jl A_4254da
            sub edx, dword ptr e
            mov ecx, dword ptr p
        A_4254cb:
            sub esi, dword ptr g_screen_w
            loop A_4254cb
            mov dword ptr p, 0
        A_4254da:
            pop ecx
            loop A_42547a
    }
}
