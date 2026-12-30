#include "match.h"

typedef struct { BYTE r, g, b, f; } Pal;

extern Pal g_pal_now[];

void  pal_black(void), pal_apply(void), trans_cut(void);
void  present_all(RECT *r);
DWORD tick_now(void);
void  wait_since(DWORD t, short n);
short sin_half_deg(short a), cos_half_deg(short a);

/* The new picture appears in a circle growing from the middle: it is shown first with bit 4 set in every pixel,
 * which are 16 black colours, and the circle is where the bit is taken away again */
// FUNCTION 0x407150
void in_13(void)
{
    short i, n;
    DWORD x0, y0, y, x;
    BYTE *dst;
    DWORD r, len, rows, off, start;

    pal_black();
    trans_cut();
    for (i = 16; i < 32; i++)
        g_pal_now[i].r = g_pal_now[i].g = g_pal_now[i].b = 0;
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        mov ecx, 64000
        mov eax, 0x10101010
    mark:
        or [edi], eax
        add edi, 4
        loop mark
        popad
        popfd
    }
    present_all(0);
    pal_apply();
    for (n = 1; n < 64; n += 2) {
        start = tick_now();
        r = n * 6;
        x0 = sin_half_deg(0) * r >> 15;
        if (x0 > 320)
            x0 = 320;
        y0 = cos_half_deg(0) * r >> 15;
        if (y0 > 200)
            y0 = 200;
        for (i = 1; i < 181; i++) {
            y = cos_half_deg(i) * r >> 15;
            if (y > 200)
                y = 200;
            x = sin_half_deg(i) * r >> 15;
            if (x > 320)
                x = 320;
            if (y == y0)
                x0 = x;
            if ((y < y0 || i == 180) && (x > x0 || i == 180)) {
                if ((x0 != 0 && y0 != 0) || i == 180) {
                    off = (200 - y0) * 640 + 320 - x0;
                    len = x0 * 2;
                    rows = y0 - y;
                    __asm {
                        pushfd
                        pushad
                        cld
                        mov edi, dst
                        add edi, off
                        mov eax, 0x0F0F0F0F
                        mov edx, rows
                    row1:
                        push edi
                        mov ecx, len
                        shr ecx, 1
                        jnc even1
                        and [edi], al
                        inc edi
                    even1:
                        shr ecx, 1
                        jnc whole1
                        and [edi], ax
                        add edi, 2
                    whole1:
                        or ecx, ecx
                        jz done1
                    quad1:
                        and [edi], eax
                        add edi, 4
                        loop quad1
                    done1:
                        pop edi
                        add edi, 640
                        dec edx
                        jnz row1
                        popad
                        popfd
                    }
                    off = (200 + y) * 640 + 320 - x0;
                    len = x0 * 2;
                    rows = y0 - y;
                    __asm {
                        pushfd
                        pushad
                        cld
                        mov edi, dst
                        add edi, off
                        mov eax, 0x0F0F0F0F
                        mov edx, rows
                    row2:
                        push edi
                        mov ecx, len
                        shr ecx, 1
                        jnc even2
                        and [edi], al
                        inc edi
                    even2:
                        shr ecx, 1
                        jnc whole2
                        and [edi], ax
                        add edi, 2
                    whole2:
                        or ecx, ecx
                        jz done2
                    quad2:
                        and [edi], eax
                        add edi, 4
                        loop quad2
                    done2:
                        pop edi
                        add edi, 640
                        dec edx
                        jnz row2
                        popad
                        popfd
                    }
                }
                x0 = x;
                y0 = y;
            }
        }
        wait_since(start, 1);
        present_all(0);
    }
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        mov ecx, 64000
        mov eax, 0x0F0F0F0F
    clear:
        and [edi], eax
        add edi, 4
        loop clear
        popad
        popfd
    }
    mem_unlock(g_front_buffer);
}
