#include "match.h"

extern HGLOBAL g_knj;
extern BYTE   *g_lock, *g_lock_pal, *g_lock_bits;
extern WORD    g_view_w, g_view_h;

void rect_grow(RECT *r, int x0, int y0, int x1, int y1);

/* One 24x24 character of the font at (x0, y0) of the front buffer, in colour `col` with a copy in colour `shadow`
 * two pixels to the right and two down; 0xFFFF for either leaves that one out.  Character 0 is a space. */
// FUNCTION 0x4025A0
void glyph_draw(short x0, short y0, short no, short col, short shadow)
{
    BYTE *src;
    int x;
    int y;
    BYTE *dst;

    if (no == 0) {
        rect_grow(&g_dirty_rect, x0, y0, x0 + 26, y0 + 26);
        return;
    }
    no--;
    src = mem_lock(g_knj);
    g_lock = mem_lock(g_front_buffer);
    g_lock_pal = g_lock + 0x28;
    g_lock_bits = g_lock_pal + 0x400;
    src += no * 72;
    y = y0;
    x = x0;
    dst = g_lock_bits + (g_view_h - y - 1) * g_view_w; dst += x;
    if (col != -1 && shadow != -1) {
        __asm {
            pushfd
            pushad
            cld
            mov ax, col
            mov dl, al
            mov ax, shadow
            mov dh, al
            mov edi, dst
            mov esi, src
            mov ebx, 24
        brow:
            mov ecx, 3
        bbyte:
            lodsb
            shl al, 1
            jae b0
            mov byte ptr [edi - 1278], dh
            mov byte ptr [edi], dl
        b0:
            inc edi
            shl al, 1
            jae b1
            mov byte ptr [edi - 1278], dh
            mov byte ptr [edi], dl
        b1:
            inc edi
            shl al, 1
            jae b2
            mov byte ptr [edi - 1278], dh
            mov byte ptr [edi], dl
        b2:
            inc edi
            shl al, 1
            jae b3
            mov byte ptr [edi - 1278], dh
            mov byte ptr [edi], dl
        b3:
            inc edi
            shl al, 1
            jae b4
            mov byte ptr [edi - 1278], dh
            mov byte ptr [edi], dl
        b4:
            inc edi
            shl al, 1
            jae b5
            mov byte ptr [edi - 1278], dh
            mov byte ptr [edi], dl
        b5:
            inc edi
            shl al, 1
            jae b6
            mov byte ptr [edi - 1278], dh
            mov byte ptr [edi], dl
        b6:
            inc edi
            shl al, 1
            jae b7
            mov byte ptr [edi - 1278], dh
            mov byte ptr [edi], dl
        b7:
            inc edi
            dec ecx
            jne bbyte
            add edi, -664
            dec ebx
            jne brow
            popad
            popfd
        }
    } else if (shadow == -1) {
        __asm {
            pushfd
            pushad
            cld
            mov ax, col
            mov dl, al
            mov edi, dst
            mov esi, src
            mov ebx, 24
        crow:
            mov ecx, 3
        cbyte:
            lodsb
            shl al, 1
            jae c0
            mov byte ptr [edi], dl
        c0:
            inc edi
            shl al, 1
            jae c1
            mov byte ptr [edi], dl
        c1:
            inc edi
            shl al, 1
            jae c2
            mov byte ptr [edi], dl
        c2:
            inc edi
            shl al, 1
            jae c3
            mov byte ptr [edi], dl
        c3:
            inc edi
            shl al, 1
            jae c4
            mov byte ptr [edi], dl
        c4:
            inc edi
            shl al, 1
            jae c5
            mov byte ptr [edi], dl
        c5:
            inc edi
            shl al, 1
            jae c6
            mov byte ptr [edi], dl
        c6:
            inc edi
            shl al, 1
            jae c7
            mov byte ptr [edi], dl
        c7:
            inc edi
            dec ecx
            jne cbyte
            add edi, -664
            dec ebx
            jne crow
            popad
            popfd
        }
    } else if (col == -1) {
        __asm {
            pushfd
            pushad
            cld
            mov ax, shadow
            mov dl, al
            mov edi, dst
            sub edi, 1278
            mov esi, src
            mov ebx, 24
        srow:
            mov ecx, 3
        sbyte:
            lodsb
            shl al, 1
            jae s0
            mov byte ptr [edi], dl
        s0:
            inc edi
            shl al, 1
            jae s1
            mov byte ptr [edi], dl
        s1:
            inc edi
            shl al, 1
            jae s2
            mov byte ptr [edi], dl
        s2:
            inc edi
            shl al, 1
            jae s3
            mov byte ptr [edi], dl
        s3:
            inc edi
            shl al, 1
            jae s4
            mov byte ptr [edi], dl
        s4:
            inc edi
            shl al, 1
            jae s5
            mov byte ptr [edi], dl
        s5:
            inc edi
            shl al, 1
            jae s6
            mov byte ptr [edi], dl
        s6:
            inc edi
            shl al, 1
            jae s7
            mov byte ptr [edi], dl
        s7:
            inc edi
            dec ecx
            jne sbyte
            add edi, -664
            dec ebx
            jne srow
            popad
            popfd
        }
    }
    rect_grow(&g_dirty_rect, x, y, x + 26, y + 26);
    mem_unlock(g_front_buffer);
    mem_unlock(g_knj);
}
