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

extern int p_0,p_1,p_2,p_3;
// FUNCTION 0x406A40
void in_5(void)
{
    extern int q_2,q_1;
    int n;
    BYTE *p;
    BYTE *q;
    BYTE *src;
    extern int q_7,q_6,q_5,q_4,q_3;
    DWORD t;
    BYTE *dst;
    extern int q_8;
    int i;
    int j;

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
