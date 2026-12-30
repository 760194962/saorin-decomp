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

// FUNCTION 0x40F030
void out_2(void)
{
    extern int q_5,q_4,q_3,q_2,q_1;
    int off;
    extern int q_7,q_6;
    short n;
    short x;
    extern int q_8;
    short ty;
    extern int q_13,q_12,q_11,q_10,q_9;
    DWORD t;
    BYTE *dst;
    extern int q_14;
    short y;
    extern int q_19,q_18,q_17,q_16,q_15;
    short k;
    short tx;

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
        mov eax, 10101010h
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
        mov eax, 10101010h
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
        mov eax, 10101010h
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
        mov eax, 10101010h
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
    g_state.chr2_r = g_state.chr2_c = g_state.chr2_l = 0xFF;
}
