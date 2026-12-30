/* Transitions to the new picture */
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

// FUNCTION 0x4065B0
void in_3(void)
{
    BYTE  done[1000];
    BYTE *dst, *src;
    int   off;
    DWORD t;
    short n, i, k, x, y;

    pal_apply();
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    random_byte(1);
    memset(done, 0, 1000);
    t = tick_now();
    rect_set(&g_dirty_rect, 640, 400, 0, 0);
    g_rand_used = 1;
    for (n = 0; n < 1000; n++) {
        random_byte(2);
        x = random_byte(2) * 40 / 256;
        y = random_byte(2) * 25 / 256;
        k = y * 40 + x;
        if (done[k]) {
            for (i = 0; i < 1000; i++) {
                k++;
                if (k >= 1000)
                    k = 0;
                if (!done[k]) {
                    x = k % 40;
                    y = k / 40;
                    break;
                }
            }
        }
        done[k] = 1;
        off = (399 - y * 16) * 640 + x * 16;
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        add edi, off
        mov esi, src
        add esi, off
        mov ecx, 16
        mov eax, 10101010h
    L1:
        movsd
        movsd
        movsd
        movsd
        sub edi, 656
        sub esi, 656
        loop L1
        popad
        popfd
    }
        rect_grow(&g_dirty_rect, x * 16, y * 16, (x + 1) * 16, (y + 1) * 16);
        if (!(n & 31)) {
            wait_since(t, 1);
            present_all(&g_dirty_rect);
            t = tick_now();
        }
    }
    present_all(0);
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
}

// FUNCTION 0x406CA0
void in_8(void)
{
    BYTE *dst, *src;
    DWORD t;
    int   x, off;
    short n, i;

    pal_apply();
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    for (n = 0; n < 56; n++) {
        t = tick_now();
        rect_set(&g_dirty_rect, 640, 400, 0, 0);
        for (i = 0; i < 16; i++) {
            x = (short)(n * 16 - i * 15);
            off = x;
            if (x >= 0 && x < 640) {
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        add edi, off
        mov esi, src
        add esi, off
        mov ecx, 400
    L1:
        movsb
        add edi, 639
        add esi, 639
        loop L1
        popad
        popfd
    }
                rect_grow(&g_dirty_rect, x, 0, x + 1, 400);
            }
        }
        present_all(&g_dirty_rect);
        wait_since(t, 2);
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
}

// FUNCTION 0x406DD0
void in_9(void)
{
    BYTE *dst, *src;
    DWORD t;
    int   off;
    short n, i, x;

    pal_apply();
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    for (n = 0; n < 56; n++) {
        t = tick_now();
        rect_set(&g_dirty_rect, 640, 400, 0, 0);
        for (i = 0; i < 16; i++) {
            x = n * 16 - i * 16;
            if (x >= 0 && x < 640) {
                off = g_dither[i] + x;
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        add edi, off
        mov esi, src
        add esi, off
        mov ecx, 100
    L1:
        movsb
        add edi, 3
        add esi, 3
        movsb
        add edi, 3
        add esi, 3
        movsb
        add edi, 3
        add esi, 3
        movsb
        add edi, 2547
        add esi, 2547
        loop L1
        popad
        popfd
    }
                rect_grow(&g_dirty_rect, x, 0, x + 16, 400);
            }
        }
        present_all(&g_dirty_rect);
        wait_since(t, 2);
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
}
