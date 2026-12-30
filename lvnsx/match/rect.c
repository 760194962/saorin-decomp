#include "match.h"

extern RECT g_dirty_window;
extern WORD g_window_w, g_window_h, g_view_w, g_view_h;

void rect_grow(RECT *r, int x0, int y0, int x1, int y1);

extern int ctx_rect_grab_0,ctx_rect_grab_1;
// FUNCTION 0x40C0C0
void rect_grab(HGLOBAL d, HGLOBAL s, short x, short y, short w, short h)
{
    BYTE *src, *dst;
    short i, j;

    dst = mem_lock(d);
    src = (BYTE *)mem_lock(s) + 0x428 + (399 - y) * 640 + x;
    for (i = 0; i < h; i++) {
        if (w & 1)
            *dst++ = *src++;
        if (w & 2)
            *((WORD *)dst)++ = *((WORD *)src)++;
        for (j = 0; j < w / 4; j++)
            *((DWORD *)dst)++ = *((DWORD *)src)++;
        src -= 640 + w;
    }
    mem_unlock(d);
    mem_unlock(s);
}

// FUNCTION 0x40C1A0
void rect_put(HGLOBAL d, HGLOBAL s, short x, short y, short w, short h)
{
    BYTE *src, *dst;
    short i, j;

    dst = (BYTE *)mem_lock(d) + 0x428 + (399 - y) * 640 + x;
    src = mem_lock(s);
    for (i = 0; i < h; i++) {
        if (w & 1)
            *dst++ = *src++;
        if (w & 2)
            *((WORD *)dst)++ = *((WORD *)src)++;
        for (j = 0; j < w / 4; j++)
            *((DWORD *)dst)++ = *((DWORD *)src)++;
        dst -= 640 + w;
    }
    mem_unlock(d);
    mem_unlock(s);
    rect_grow(&g_dirty_rect, x, y, x + w, y + h);
}

// FUNCTION 0x40BF00
void rect_fill(HGLOBAL dib, short x0, short y0, short x1, short y1, WORD col)
{
    int   w, h;
    BYTE *p;
    DWORD c4;

    c4 = (WORD)(col * 0x101);
    c4 = c4 + (c4 << 16);
    w = x1 - x0 + 1;
    h = y1 - y0 + 1;
    p = (BYTE *)mem_lock(dib) + 0x428;
    p += (399 - y0) * 640 + x0;
    __asm {
        pushfd
        pushad
        cld
        mov edi, p
        mov eax, c4
        mov edx, h
    L1:
        push edi
        mov ecx, w
        shr ecx, 1
        jnc L2
        stosb
    L2:
        shr ecx, 1
        jnc L3
        stosw
    L3:
        rep stosd
        pop edi
        sub edi, 640
        dec edx
        jnz L1
        popad
        popfd
    }
    mem_unlock(dib);
}
