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
// FUNCTION 0x4061D0
void in_2(void)
{
    extern int q_2,q_1;
    BYTE *src;
    extern int q_3;
    short tx;
    extern int q_4;
    short k;
    int off;
    extern int q_5;
    short ty;
    BYTE *dst;
    short n;
    extern int q_7,q_6;
    DWORD t;
    extern int q_9,q_8;
    short y;
    extern int q_11,q_10;
    short x;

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
