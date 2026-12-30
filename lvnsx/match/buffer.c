/* Whole-screen copies between a picture buffer and plain memory */
#include "match.h"

extern WORD g_half_x[];

void rect_set(RECT *r, int x0, int y0, int x1, int y1);
void present_all(RECT *r);

// FUNCTION 0x402860
void trans_half(BYTE n)
{
    BYTE *dst, *src;

    dst = (BYTE *)mem_lock(g_front_buffer) + g_half_x[n] + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + g_half_x[n] + 0x428;
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        mov esi, src
        mov ebx, 400
    row:
        mov ecx, 80
        rep movsd
        add edi, 320
        add esi, 320
        dec ebx
        jnz row
        popad
        popfd
    }
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    rect_set(&g_dirty_rect, g_half_x[n], 0, g_half_x[n] + 320, 400);
    present_all(&g_dirty_rect);
}

// FUNCTION 0x40A4D0
void buffer_to_raw(HGLOBAL d, HGLOBAL s)
{
    BYTE *dst, *src;

    dst = mem_lock(d);
    src = (BYTE *)mem_lock(s) + 0x428;
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        mov esi, src
        mov ecx, 0xFA00
        rep movsd
        popad
        popfd
    }
    mem_unlock(d);
    mem_unlock(s);
}

// FUNCTION 0x40A530
void raw_to_buffer(HGLOBAL d, HGLOBAL s)
{
    BYTE *dst, *src;

    dst = (BYTE *)mem_lock(d) + 0x428;
    src = mem_lock(s);
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        mov esi, src
        mov ecx, 0xFA00
        rep movsd
        popad
        popfd
    }
    mem_unlock(d);
    mem_unlock(s);
}

// FUNCTION 0x40A590
void raw_to_buffer_half(HGLOBAL d, HGLOBAL s, short x)
{
    BYTE *dst, *src;

    dst = (BYTE *)mem_lock(d) + x + 0x428;
    src = (BYTE *)mem_lock(s) + x;
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        mov esi, src
        mov ebx, 400
    row:
        mov ecx, 80
        rep movsd
        add edi, 320
        add esi, 320
        dec ebx
        jnz row
        popad
        popfd
    }
    mem_unlock(d);
    mem_unlock(s);
}
