#include <windows.h>

extern int pad0, pad1, pad2, pad3, pad4, pad5, pad6, pad7, pad8, pad9, pad10, pad11, pad12, pad13, pad14, pad15, pad16, pad17, pad18, pad19, pad20, pad21;     // moves the symbols that follow in the compiler's memory

int font_set_size();
int screen_put_glyph(int, int, int, int, int, char);
int screen_put_layer();
int timer_start();
int layer_free(int a1);
int layer_put_glyph(int a1, int a2, int a3, int a4, int a5, char a6, int a7);
int text_get_glyph(int a1);
int text_get_number(int a1, int a2);
int text_put_char(int a1, int a2, int a3, int a4, char a5, char a6, int a7);
int text_put_char_screen(int a1, int a2, int a3, int a4, char a5, char a6);
int text_reset(void);
int text_set_color(int a1);
int text_set_shadow(int a1);

extern int g_font_size;
extern int g_text_x;
extern int g_text_y;
extern int g_text_left;
extern int g_text_skip;
extern int g_text_time;
extern char g_text_shadow;
extern int g_text_nowait;
extern char g_text_color;
extern int g_text_key_wait;
extern int g_text_delay;
extern int g_text_end;
extern int g_glyph_matrix;
extern int g_glyph_bits;
extern int g_glyph;
extern int g_glyph_w;
extern int g_glyph_h;
extern int g_text_dc;
extern int g_layer_show[];
extern int g_layer_mem[];
extern int g_layer_data[];
extern int g_layer_w[];
extern int g_layer_h[];
extern int g_layer_x[];
extern int g_layer_y[];

// FUNCTION 0x427880
int text_put_screen(int a1, int a2, int a3, int a4, int a5, int a6)
{
    int p;

    font_set_size(a6);
    while (1) {
        p = *(unsigned char *)a1;
        if (!p) {
            return;
        }
        if ((unsigned)p < 128 || ((unsigned)p >= 160 && (unsigned)p <= 223 || (unsigned)p >= 254)) {
            text_put_char_screen(p, a2, a3, g_font_size, a4, a5);
            a2 += g_font_size;
            a1++;
        } else {
            p <<= 8;
            a1++;
            p |= *(unsigned char *)a1;
            text_put_char_screen(p, a2, a3, g_font_size, a4, a5);
            a2 += g_font_size;
            a1++;
        }
    }
}

// FUNCTION 0x42795C
int text_step(int a1, int a2, int a3, int a4, int a5)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;

    d = 0;
    a1 += a4;
    c = 0;
    p = 0;
    while (1) {
        f = *(unsigned char *)a1;
        if (!f) {
            break;
        }
        a1++;
        d++;
        e = 1;
        switch (f) {
        case 114:
            p = 0;
            b = text_get_number(a1, (int)&a);
            if (!b) {
                g_text_y += g_font_size;
            } else {
                a1 += b;
                d += b;
                g_text_y += a;
            }
            g_text_x = g_text_left;
            e = 0;
            break;
        case 99:
            p = 0;
            b = text_get_number(a1, (int)&a);
            if (!b) {
            } else {
                a1 += b;
                d += b;
            }
            text_set_color(a);
            e = 0;
            break;
        case 98:
            p = 0;
            b = text_get_number(a1, (int)&a);
            if (!b) {
            } else {
                a1 += b;
                d += b;
            }
            text_set_shadow(a);
            e = 0;
            break;
        case 102:
            p = 0;
            b = text_get_number(a1, (int)&a);
            if (!b) {
                font_set_size(24);
            } else {
                a1 += b;
                d += b;
                font_set_size(a);
            }
            e = 0;
            break;
        case 119:
            g_text_time += g_text_delay;
            p = 1;
            b = text_get_number(a1, (int)&a);
            if (!b) {
                g_text_delay = 0;
            } else {
                a1 += b;
                d += b;
                g_text_delay = a;
            }
            e = 0;
            break;
        case 116:
            g_text_time += g_text_delay;
            p = 0;
            b = text_get_number(a1, (int)&a);
            if (!b) {
                g_text_delay = 0;
            } else {
                a1 += b;
                d += b;
                g_text_delay = a;
            }
            e = 0;
            g_text_time -= g_text_delay;
            break;
        case 115:
            p = 0;
            c = 1;
            e = 0;
            break;
        case 101:
            p = 0;
            c = 0;
            e = 0;
            break;
        case 110:
            p = 0;
            g_text_nowait = 1;
            e = 0;
            break;
        case 103:
            p = 0;
            timer_start((int)&g_text_time);
            e = 0;
            break;
        case 123:
            timer_start((int)&g_text_time);
            p = 0;
            text_reset();
            g_text_x = a2;
            g_text_y = a3;
            g_text_left = a2;
            e = 0;
            break;
        case 107:
            p = 1;
            g_text_key_wait = 1;
            g_text_skip = 0;
            e = 0;
            break;
        case 125:
            p = 1;
            g_text_end = 1;
            e = 0;
            break;
        }
        if (e == 1) {
            p = 1;
            if ((unsigned)f < 128 || ((unsigned)f >= 160 && (unsigned)f <= 223 || (unsigned)f >= 254)) {
                text_put_char(f, g_text_x, g_text_y, g_font_size, g_text_color, g_text_shadow, a5);
                g_text_x += g_font_size;
            } else {
                f <<= 8;
                f |= *(unsigned char *)a1;
                a1++;
                d++;
                text_put_char(f, g_text_x, g_text_y, g_font_size, g_text_color, g_text_shadow, a5);
                g_text_x += g_font_size;
            }
        }
        if (!c && (p == 1 && (!g_text_skip || (g_text_nowait == 1 || g_text_key_wait == 1)))) {
            break;
        }
    }
    if (g_text_end == 1 || g_text_key_wait == 1) {
        g_text_time = 0;
    } else if (e == 1) {
        g_text_time += g_text_delay;
    }
    return d;
}

// FUNCTION 0x427E98
int text_put(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    int p;

    font_set_size(a6);
    while (1) {
        p = *(unsigned char *)a1;
        if (!p) {
            return;
        }
        if ((unsigned)p < 128 || ((unsigned)p >= 160 && (unsigned)p <= 223 || (unsigned)p >= 254)) {
            text_put_char(p, a2, a3, g_font_size, a4, a5, a7);
            a2 += g_font_size;
            a1++;
        } else {
            p <<= 8;
            a1++;
            p |= *(unsigned char *)a1;
            text_put_char(p, a2, a3, g_font_size, a4, a5, a7);
            a2 += g_font_size;
            a1++;
        }
    }
}

// FUNCTION 0x427F7C
int text_reset(void)
{
    g_text_skip = 0;
    g_text_nowait = 0;
    g_text_key_wait = 0;
    g_text_end = 0;
    g_text_delay = 0;
    text_set_color(0);
    text_set_shadow(0);
    font_set_size(24);
}

// FUNCTION 0x427FD7
int text_set_color(int a1)
{
    if (a1 >= 256) {
        a1 = 0;
    }
    g_text_color = *(char *)&a1;
}

// FUNCTION 0x427FFE
int text_set_shadow(int a1)
{
    if (a1 >= 256) {
        a1 = 0;
    }
    g_text_shadow = *(char *)&a1;
}

// FUNCTION 0x428025
int text_get_number(int a1, int a2)
{
    unsigned char p;
    int a;

    a = 0;
    *(int *)a2 = 0;
    while (1) {
        p = *(char *)a1;
        a1++;
        if (p < 48 || p > 57) {
            break;
        }
        a++;
        *(int *)a2 = *(int *)a2 * 10 + (p - 48);
    }
    return a;
}

extern int pad22, pad23, pad24, pad25, pad26, pad27, pad28, pad29, pad30, pad31, pad32, pad33;     // moves the symbols that follow in the compiler's memory
// FUNCTION 0x428095
int text_put_char_screen(int a1, int a2, int a3, int a4, char a5, char a6)
{
    int p;
    int a;
    int b;

    p = text_get_glyph(a1);
    if (!p) {
        return;
    }
    a = *(unsigned short *)p;
    b = *(unsigned short *)(p + 2);
    if (a1 == 33090 || a1 == 33089) {
        a2++;
    } else if (a < a4) {
        a2 += a4 - a >> 1;
    }
    if (a1 == 33090 || (a1 == 33089 || (a1 == 33439 || (a1 == 33441 || (a1 == 33443 || (a1 == 33445 || (a1 == 33447 || (a1 == 33505 || (a1 == 33507 || (a1 == 33509 || a1 == 33473)))))))))) {
        if (a4 > b) {
            a3 += a4 - b;
        }
    } else if (a4 > b) {
        a3 += a4 - b >> 1;
    }
    if (*(unsigned char *)&a6) {
        screen_put_glyph(a2 + 1, a3 + 1, 0, 0, p, a6);
    }
    screen_put_glyph(a2, a3, 0, 0, p, a5);
}

extern int pad34, pad35, pad36, pad37;     // moves the symbols that follow in the compiler's memory
// FUNCTION 0x42821A
int text_put_char(int a1, int a2, int a3, int a4, char a5, char a6, int a7)
{
    int p;
    int a;
    int b;

    p = text_get_glyph(a1);
    if (!p) {
        return;
    }
    a = *(unsigned short *)p;
    b = *(unsigned short *)(p + 2);
    if (a1 == 33090 || a1 == 33089) {
        a2++;
    } else if (a4 > a) {
        a2 += a4 - a >> 1;
    }
    if (a1 == 33090 || (a1 == 33089 || (a1 == 33439 || (a1 == 33441 || (a1 == 33443 || (a1 == 33445 || (a1 == 33447 || (a1 == 33505 || (a1 == 33507 || (a1 == 33509 || a1 == 33473)))))))))) {
        if (a4 > b) {
            a3 += a4 - b;
        }
    } else if (a4 > b) {
        a3 += a4 - b >> 1;
    }
    if (*(unsigned char *)&a6) {
        layer_put_glyph(a2 + 1, a3, 0, 0, p, a6, a7);
        layer_put_glyph(a2, a3 + 1, 0, 0, p, a6, a7);
    }
    layer_put_glyph(a2, a3, 0, 0, p, a5, a7);
}

extern int pad38, pad39, pad40;     // moves the symbols that follow in the compiler's memory
// FUNCTION 0x4283C7
int text_get_glyph(int a1)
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
    int j;
    int k;
    int l;

    if (GetGlyphOutlineA(g_text_dc, a1, 0, (int)&g_glyph_w, 0, 0, (int)&g_glyph_matrix) == -1) {
        return 0;
    }
    p = GetGlyphOutlineA(g_text_dc, a1, 1, (int)&g_glyph_w, 0, 0, (int)&g_glyph_matrix);
    e = (int)&g_glyph_bits;
    GetGlyphOutlineA(g_text_dc, a1, 1, (int)&g_glyph_w, p, e, (int)&g_glyph_matrix);
    c = (unsigned)(g_glyph_w + 7) >> 3;
    l = ((unsigned)(g_glyph_w + 31 & -32) >> 3) - c;
    k = g_glyph_w & 7;
    a = g_glyph_w;
    d = g_glyph_h;
    f = (int)&g_glyph;
    j = (int)&g_glyph;
    *(short *)j = a;
    *(short *)(j + 2) = d;
    f += 4;
    for (g = 0; d > g; g++) {
        for (h = 0; c > h; h++) {
            b = *(char *)e;
            e++;
            if (c - 1 != h || !k) {
                for (i = 0; i < 8; i++) {
                    if (b & 128) {
                        *(char *)f = 1;
                        f++;
                    } else {
                        *(char *)f = 0;
                        f++;
                    }
                    b <<= 1;
                }
            } else {
                for (i = 0; k > i; i++) {
                    if (b & 128) {
                        *(char *)f = 1;
                        f++;
                    } else {
                        *(char *)f = 0;
                        f++;
                    }
                    b <<= 1;
                }
            }
        }
        for (h = 0; l > h; h++) {
            e++;
        }
    }
    return (int)&g_glyph;
}

// FUNCTION 0x4285D2
int layer_init(void)
{
    int p;

    for (p = 0; p < 30; p++) {
        g_layer_show[p * 7] = 0;
        g_layer_mem[p * 7] = 0;
        g_layer_data[p * 7] = 0;
    }
}

// FUNCTION 0x42863D
int layer_create(int a1, int a2, int a3)
{
    if (a3 < 30) {
        layer_free(a3);
        g_layer_w[a3 * 7] = a1;
        g_layer_h[a3 * 7] = a2;
        g_layer_mem[a3 * 7] = GlobalAlloc(8258, g_layer_h[a3 * 7] * g_layer_w[a3 * 7] + 4);
        g_layer_data[a3 * 7] = GlobalLock(g_layer_mem[a3 * 7]);
        *(short *)g_layer_data[a3 * 7] = a1;
        *(short *)(g_layer_data[a3 * 7] + 2) = a2;
    }
}

// FUNCTION 0x428721
int layer_free(int a1)
{
    if (a1 < 30 && g_layer_mem[a1 * 7]) {
        GlobalUnlock(g_layer_mem[a1 * 7]);
        GlobalFree(g_layer_mem[a1 * 7]);
        g_layer_mem[a1 * 7] = 0;
        g_layer_data[a1 * 7] = 0;
        g_layer_show[a1 * 7] = 0;
    }
}

// FUNCTION 0x4287BD
int layer_free_all(void)
{
    int p;

    for (p = 0; p < 30; p++) {
        if (g_layer_mem[p * 7]) {
            GlobalUnlock(g_layer_mem[p * 7]);
            GlobalFree(g_layer_mem[p * 7]);
            g_layer_mem[p * 7] = 0;
            g_layer_data[p * 7] = 0;
            g_layer_show[p * 7] = 0;
        }
    }
}

// FUNCTION 0x428870
int layer_draw_all(void)
{
    int p;

    for (p = 0; p < 30; p++) {
        if (g_layer_show[p * 7] == 1 && g_layer_data[p * 7]) {
            screen_put_layer(g_layer_x[p * 7], g_layer_y[p * 7], 0, 0, g_layer_data[p * 7]);
        }
    }
}

// FUNCTION 0x42890E
int layer_clear(int a1)
{
    int p;
    int a;
    int b;

    if (!g_layer_data[a1 * 7]) {
        return;
    }
    a = g_layer_w[a1 * 7] * g_layer_h[a1 * 7];
    b = a & 3;
    a >>= 2;
    p = g_layer_data[a1 * 7] + 4;
    __asm {
            mov esi, dword ptr p
            xor eax, eax
            mov ecx, dword ptr a
        A_428986:
            mov dword ptr [esi], eax
            add esi, 4
            loop A_428986
    }
    if (b) {
        __asm {
                mov ecx, dword ptr b
            A_42899a:
                mov byte ptr [esi], al
                inc esi
                loop A_42899a
        }
    }
}

extern int pad41, pad42, pad43, pad44, pad45, pad46;     // moves the symbols that follow in the compiler's memory
// FUNCTION 0x4289A4
int layer_put_glyph(int a1, int a2, int a3, int a4, int a5, char a6, int a7)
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

    if (!g_layer_data[a7 * 7]) {
        return 1;
    }
    c = *(unsigned short *)a5;
    a5 += 2;
    g = *(unsigned short *)a5;
    a5 += 2;
    if (c <= 0) {
        return 0;
    }
    if (g <= 0) {
        return 0;
    }
    a1 -= a3;
    a3 = 0;
    a2 -= a4;
    a4 = 0;
    if (g_layer_w[a7 * 7] <= a1) {
        return 1;
    }
    if (g_layer_h[a7 * 7] <= a2) {
        return 1;
    }
    if (a1 < 0) {
        e = -a1;
        i = a1 + c;
        if (i <= 0) {
            return 1;
        }
        p = 0;
    } else {
        e = 0;
        i = c;
        p = a1;
    }
    d = g_layer_w[a7 * 7] - p;
    if (d < i) {
        i = d;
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
    d = g_layer_h[a7 * 7] - b;
    if (d < j) {
        j = d;
    }
    a5 += c * f + e;
    a = g_layer_data[a7 * 7] + 4;
    a += g_layer_w[a7 * 7] * b + p;
    h = g_layer_w[a7 * 7];
    __asm {
            mov ebx, dword ptr a
            mov esi, dword ptr a5
            mov ah, byte ptr a6
            mov ecx, dword ptr j
        A_428bc6:
            push ecx
            mov edx, ebx
            mov edi, esi
            mov ecx, dword ptr i
        A_428bce:
            mov al, byte ptr [esi]
            cmp al, 0
            je A_428bda
            mov byte ptr [ebx], ah
        A_428bda:
            inc esi
            inc ebx
            loop A_428bce
            mov ebx, edx
            mov esi, edi
            add ebx, dword ptr h
            add esi, dword ptr c
            pop ecx
            loop A_428bc6
    }
}
