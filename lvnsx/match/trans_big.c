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
extern WORD     g_view_w, g_view_h;
extern volatile WORD g_window_w, g_window_h;
extern HPALETTE g_hpal;

void buffer_copy(HGLOBAL dst, HGLOBAL src);

extern int ctx_out_2_0,ctx_out_2_1,ctx_out_2_2,ctx_out_2_3,ctx_out_2_4,ctx_out_2_5,ctx_out_2_6,ctx_out_2_7,ctx_out_2_8,ctx_out_2_9,ctx_out_2_10,ctx_out_2_11,ctx_out_2_12,ctx_out_2_13,ctx_out_2_14,ctx_out_2_15,ctx_out_2_16;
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

