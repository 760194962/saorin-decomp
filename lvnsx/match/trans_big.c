/* The spiral transition, both ways, and the slower ways of showing a picture */
#include "match.h"
#include "state.h"

extern WORD g_low, g_rand_used;
extern WORD g_dither[16];

void  pal_apply(void);
DWORD tick_now(void);
void  wait_since(DWORD t, short n);
void  buffer_clear(HGLOBAL h);
void  present_all(RECT *r);
void  rect_set(RECT *r, int x0, int y0, int x1, int y1);
void  rect_grow(RECT *r, int x0, int y0, int x1, int y1);
WORD  random_byte(WORD mode);

extern char     g_spiral_out[100], g_spiral_in[100];
extern BYTE    *g_lock, *g_lock_bits;
extern WORD     g_view_w, g_view_h, g_window_w, g_window_h;
extern HPALETTE g_hpal;

void buffer_copy(HGLOBAL dst, HGLOBAL src);

extern int ctx_out_2_0,ctx_out_2_1,ctx_out_2_2,ctx_out_2_3,ctx_out_2_4,ctx_out_2_5,ctx_out_2_6,ctx_out_2_7,ctx_out_2_8,ctx_out_2_9,ctx_out_2_10,ctx_out_2_11,ctx_out_2_12,ctx_out_2_13,ctx_out_2_14,ctx_out_2_15,ctx_out_2_16;
// FUNCTION 0x406080
void in_2(void)
{
    BYTE *dst, *src;
    int   off;
    DWORD t;
    short k, tx, ty, n, x, y;

    pal_apply();
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    k = 96;
    x = g_spiral_in[98];
    y = g_spiral_in[99];
    off = (399 - y * 16) * 640 + x * 16;
    n = 0;
    t = tick_now();
    rect_set(&g_dirty_rect, 640, 400, 0, 0);
    for (; ; k -= 2) {
        tx = g_spiral_in[k];
        ty = g_spiral_in[k + 1];
        if (x != tx) {
            if (x < tx) {
                while (x < tx) {
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        mov esi, src
        add edi, off
        add esi, off
        mov ecx, 16
    L5:
        movsd
        movsd
        movsd
        movsd
        sub edi, 656
        sub esi, 656
        loop L5
        popad
        popfd
    }
                    off += 16;
                    rect_grow(&g_dirty_rect, x * 16, y * 16, (x + 1) * 16, (y + 1) * 16);
                    n++;
                    if (!(n & 7)) {
                        wait_since(t, 2);
                        present_all(&g_dirty_rect);
                        t = tick_now();
                    }
                    x++;
                }
            } else {
                while (x > tx) {
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        mov esi, src
        add edi, off
        add esi, off
        mov ecx, 16
    L6:
        movsd
        movsd
        movsd
        movsd
        sub edi, 656
        sub esi, 656
        loop L6
        popad
        popfd
    }
                    off -= 16;
                    rect_grow(&g_dirty_rect, x * 16, y * 16, (x + 1) * 16, (y + 1) * 16);
                    n++;
                    if (!(n & 7)) {
                        wait_since(t, 2);
                        present_all(&g_dirty_rect);
                        t = tick_now();
                    }
                    x--;
                }
            }
        } else {
            if (y < ty) {
                while (y < ty) {
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        mov esi, src
        add edi, off
        add esi, off
        mov ecx, 16
    L7:
        movsd
        movsd
        movsd
        movsd
        sub edi, 656
        sub esi, 656
        loop L7
        popad
        popfd
    }
                    off -= 16 * 640;
                    rect_grow(&g_dirty_rect, x * 16, y * 16, (x + 1) * 16, (y + 1) * 16);
                    n++;
                    if (!(n & 7)) {
                        wait_since(t, 2);
                        present_all(&g_dirty_rect);
                        t = tick_now();
                    }
                    y++;
                }
            } else {
                while (y > ty) {
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        mov esi, src
        add edi, off
        add esi, off
        mov ecx, 16
    L8:
        movsd
        movsd
        movsd
        movsd
        sub edi, 656
        sub esi, 656
        loop L8
        popad
        popfd
    }
                    off += 16 * 640;
                    rect_grow(&g_dirty_rect, x * 16, y * 16, (x + 1) * 16, (y + 1) * 16);
                    n++;
                    if (!(n & 7)) {
                        wait_since(t, 2);
                        present_all(&g_dirty_rect);
                        t = tick_now();
                    }
                    y--;
                }
            }
        }
        if (k == 0)
            break;
    }
    present_all(0);
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
}

// FUNCTION 0x4067D0
void in_4(void)
{
    BYTE *dst, *src, *p, *q, *p0, *q0;
    DWORD t;
    int   i, n;

    pal_apply();
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    for (i = 0; i <= 32; i++) {
        t = tick_now();
        if (i == 0) {
            p0 = dst + 0x2810;
            q0 = src + 0x2810;
    __asm {
        pushfd
        pushad
        cld
        mov edi, p0
        mov esi, q0
        mov ebx, 12
    L9:
        mov ecx, 20
    L10:
        movsb
        add edi, 31
        add esi, 31
        loop L10
        add edi, 19840
        add esi, 19840
        dec ebx
        jne L9
        popad
        popfd
    }
        } else {
            n = i;
            p = dst + i + 0x2810;
            q = src + i + 0x2810;
    __asm {
        pushfd
        pushad
        cld
        mov edi, p
        mov esi, q
        mov edx, n
        xor dh, dh
        xor al, al
    L11:
        cmp dl, 16
        jge L14
        cmp dh, 16
        jge L14
        mov ebx, 13
        cmp dh, 0
        jl L12
        mov ebx, 12
    L12:
        mov ecx, 20
    L13:
        movsb
        add edi, 31
        add esi, 31
        loop L13
        add edi, 19840
        add esi, 19840
        dec ebx
        jne L12
    L14:
        mov edi, p
        add edi, 639
        mov p, edi
        mov esi, q
        add esi, 639
        mov q, esi
        inc dh
        dec dl
        jne L11
    L15:
        cmp dl, 240
        jl L18
        cmp dh, 16
        jge L18
        mov ebx, 13
        cmp dh, 0
        jl L16
        mov ebx, 12
    L16:
        mov ecx, 20
    L17:
        movsb
        add edi, 31
        add esi, 31
        loop L17
        add edi, 19840
        add esi, 19840
        dec ebx
        jne L16
    L18:
        mov edi, p
        add edi, -641
        mov p, edi
        mov esi, q
        add esi, -641
        mov q, esi
        dec dl
        dec dh
        jne L15
    L19:
        cmp dl, 240
        jl L22
        cmp dh, 240
        jl L22
        mov ebx, 13
        cmp dh, 0
        jl L20
        mov ebx, 12
    L20:
        mov ecx, 20
    L21:
        movsb
        add edi, 31
        add esi, 31
        loop L21
        add edi, 19840
        add esi, 19840
        dec ebx
        jne L20
    L22:
        mov edi, p
        add edi, -639
        mov p, edi
        mov esi, q
        add esi, -639
        mov q, esi
        dec dh
        inc dl
        jne L19
    L23:
        cmp dl, 16
        jge L26
        cmp dh, 240
        jl L26
        mov ebx, 13
        cmp dh, 0
        jl L24
        mov ebx, 12
    L24:
        mov ecx, 20
    L25:
        movsb
        add edi, 31
        add esi, 31
        loop L25
        add edi, 19840
        add esi, 19840
        dec ebx
        jne L24
    L26:
        mov edi, p
        add edi, 641
        mov p, edi
        mov esi, q
        add esi, 641
        mov q, esi
        inc dl
        inc dh
        jne L23
        popad
        popfd
    }
        }
        present_all(0);
        wait_since(t, 3);
    }
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
}

extern int ctx_in_5_0;

// FUNCTION 0x406A40
void in_5(void)
{
    BYTE *dst, *src, *p, *q;
    DWORD t;
    int   i, j, n;

    pal_apply();
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    for (i = 0; i < 52; i++) {
        t = tick_now();
        for (j = 0; j < 20; j++) {
            n = i - j;
            if (n >= 0) {
                p = dst + j * 32 + n + 0x2810;
                q = src + j * 32 + n + 0x2810;
                if (n == 0) {
    __asm {
        pushfd
        pushad
        cld
        mov edi, p
        mov esi, q
        mov ecx, 12
    L27:
        movsb
        add edi, 20479
        add esi, 20479
        loop L27
        popad
        popfd
    }
                } else {
    __asm {
        pushfd
        pushad
        cld
        mov edi, p
        mov esi, q
        mov edx, n
        xor dh, dh
    L28:
        cmp dl, 16
        jge L30
        cmp dh, 16
        jge L30
        mov ecx, 13
        cmp dh, 0
        jl L29
        mov ecx, 12
    L29:
        movsb
        add edi, 20479
        add esi, 20479
        loop L29
    L30:
        mov edi, p
        add edi, 639
        mov p, edi
        mov esi, q
        add esi, 639
        mov q, esi
        inc dh
        dec dl
        jne L28
    L31:
        cmp dl, 240
        jl L33
        cmp dh, 16
        jge L33
        mov ecx, 13
        cmp dh, 0
        jl L32
        mov ecx, 12
    L32:
        movsb
        add edi, 20479
        add esi, 20479
        loop L32
    L33:
        mov edi, p
        add edi, -641
        mov p, edi
        mov esi, q
        add esi, -641
        mov q, esi
        dec dl
        dec dh
        jne L31
    L34:
        cmp dl, 240
        jl L36
        cmp dh, 240
        jl L36
        mov ecx, 13
        cmp dh, 0
        jl L35
        mov ecx, 12
    L35:
        movsb
        add edi, 20479
        add esi, 20479
        loop L35
    L36:
        mov edi, p
        add edi, -639
        mov p, edi
        mov esi, q
        add esi, -639
        mov q, esi
        dec dh
        inc dl
        jne L34
    L37:
        cmp dl, 16
        jge L39
        cmp dh, 240
        jl L39
        mov ecx, 13
        cmp dh, 0
        jl L38
        mov ecx, 12
    L38:
        movsb
        add edi, 20479
        add esi, 20479
        loop L38
    L39:
        mov edi, p
        add edi, 641
        mov p, edi
        mov esi, q
        add esi, 641
        mov q, esi
        inc dl
        inc dh
        jne L37
        popad
        popfd
    }
                }
            }
        }
        present_all(0);
        wait_since(t, 3);
    }
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
}

extern int ctx_in_10_0,ctx_in_10_1,ctx_in_10_2,ctx_in_10_3,ctx_in_10_4,ctx_in_10_5,ctx_in_10_6,ctx_in_10_7,ctx_in_10_8,ctx_in_10_9,ctx_in_10_10,ctx_in_10_11,ctx_in_10_12,ctx_in_10_13,ctx_in_10_14,ctx_in_10_15,ctx_in_10_16,ctx_in_10_17,ctx_in_10_18,ctx_in_10_19;
extern int ctx_in_10_0,ctx_in_10_1,ctx_in_10_2,ctx_in_10_3,ctx_in_10_4,ctx_in_10_5,ctx_in_10_6,ctx_in_10_7,ctx_in_10_8,ctx_in_10_9,ctx_in_10_10,ctx_in_10_11,ctx_in_10_12,ctx_in_10_13,ctx_in_10_14,ctx_in_10_15,ctx_in_10_16,ctx_in_10_17,ctx_in_10_18,ctx_in_10_19,ctx_in_10_20,ctx_in_10_21,ctx_in_10_22,ctx_in_10_23,ctx_in_10_24,ctx_in_10_25,ctx_in_10_26,ctx_in_10_27,ctx_in_10_28,ctx_in_10_29,ctx_in_10_30,ctx_in_10_31,ctx_in_10_32,ctx_in_10_33,ctx_in_10_34,ctx_in_10_35,ctx_in_10_36,ctx_in_10_37,ctx_in_10_38;

// FUNCTION 0x40F030
void out_2(void)
{
    BYTE *dst;
    int   off;
    DWORD t;
    short k, tx, ty, n, x, y;

    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    k = 2;
    x = g_spiral_out[0];
    y = g_spiral_out[1];
    off = (399 - y * 16) * 640 + x * 16;
    n = 0;
    t = tick_now();
    rect_set(&g_dirty_rect, 640, 400, 0, 0);
    do {
        tx = g_spiral_out[k];
        ty = g_spiral_out[k + 1];
        if (tx != x) {
            if (tx > x) {
                while (tx > x) {
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        add edi, off
        mov ecx, 16
        xor eax, eax
    L1:
        stosd
        stosd
        stosd
        stosd
        sub edi, 656
        loop L1
        popad
        popfd
    }
                    off += 16;
                    rect_grow(&g_dirty_rect, x * 16, y * 16, (x + 1) * 16, (y + 1) * 16);
                    n++;
                    if (!(n & 7)) {
                        wait_since(t, 2);
                        present_all(&g_dirty_rect);
                        t = tick_now();
                    }
                    x++;
                }
            } else {
                while (tx < x) {
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        add edi, off
        mov ecx, 16
        xor eax, eax
    L2:
        stosd
        stosd
        stosd
        stosd
        sub edi, 656
        loop L2
        popad
        popfd
    }
                    off -= 16;
                    rect_grow(&g_dirty_rect, x * 16, y * 16, (x + 1) * 16, (y + 1) * 16);
                    n++;
                    if (!(n & 7)) {
                        wait_since(t, 2);
                        present_all(&g_dirty_rect);
                        t = tick_now();
                    }
                    x--;
                }
            }
        } else {
            if (ty > y) {
                while (ty > y) {
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        add edi, off
        mov ecx, 16
        xor eax, eax
    L3:
        stosd
        stosd
        stosd
        stosd
        sub edi, 656
        loop L3
        popad
        popfd
    }
                    off -= 16 * 640;
                    rect_grow(&g_dirty_rect, x * 16, y * 16, (x + 1) * 16, (y + 1) * 16);
                    n++;
                    if (!(n & 7)) {
                        wait_since(t, 2);
                        present_all(&g_dirty_rect);
                        t = tick_now();
                    }
                    y++;
                }
            } else {
                while (ty < y) {
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        add edi, off
        mov ecx, 16
        xor eax, eax
    L4:
        stosd
        stosd
        stosd
        stosd
        sub edi, 656
        loop L4
        popad
        popfd
    }
                    off += 16 * 640;
                    rect_grow(&g_dirty_rect, x * 16, y * 16, (x + 1) * 16, (y + 1) * 16);
                    n++;
                    if (!(n & 7)) {
                        wait_since(t, 2);
                        present_all(&g_dirty_rect);
                        t = tick_now();
                    }
                    y--;
                }
            }
        }
        k += 2;
    } while (k < sizeof(g_spiral_out));
    present_all(0);
    mem_unlock(g_front_buffer);
    buffer_clear(g_back_buffer);
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
}

extern int ctx_in_2_0,ctx_in_2_1,ctx_in_2_2,ctx_in_2_3,ctx_in_2_4,ctx_in_2_5,ctx_in_2_6,ctx_in_2_7,ctx_in_2_8,ctx_in_2_9,ctx_in_2_10,ctx_in_2_11,ctx_in_2_12,ctx_in_2_13,ctx_in_2_14,ctx_in_2_15,ctx_in_2_16,ctx_in_2_17,ctx_in_2_18,ctx_in_2_19,ctx_in_2_20,ctx_in_2_21,ctx_in_2_22,ctx_in_2_23,ctx_in_2_24,ctx_in_2_25,ctx_in_2_26;
