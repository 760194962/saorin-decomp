#include "match.h"

typedef struct { BYTE r, g, b, f; } Pal;

extern Pal  g_pal_target[16], g_pal_before[16], g_pal_chr[16];
extern WORD g_fade_steps;

void  pal_apply(void);
void  present_all(RECT *r);
DWORD tick_now(void);
void  wait_since(DWORD t, short n);
void  buffer_copy(HGLOBAL d, HGLOBAL s);
void  pal_copy(Pal *dst, Pal *src);

#define OLD(c) (n >= steps ? 0 : g_pal_before[lo].c * (steps - n) / steps)
#define NEW(c) (n < 0 ? 0 : g_pal_chr[hi].c * (n + 1) / steps)

/* Cross-fade between two pictures of four colours: the old one stays in the low two bits of each pixel, the new one is put in
 * the next two, and the 16 colours go from "what the low bits say" to "what the high bits say" */
// FUNCTION 0x407650
void in_18(void)
{
    int   steps, a;
    BYTE *dst;
    int   i;
    DWORD t;
    BYTE *src;
    int   n, b, lo, hi;

    for (i = 0; i < 16; i++) {
        g_pal_target[i].r = g_pal_before[i & 3].r;
        g_pal_target[i].g = g_pal_before[i & 3].g;
        g_pal_target[i].b = g_pal_before[i & 3].b;
    }
    pal_apply();
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    __asm {
        pushfd
        pushad
        cld
        mov esi, src
        mov edi, dst
        mov ecx, 64000
    add_new:
        lodsd
        shl eax, 2
        or [edi], eax
        add edi, 4
        loop add_new
        popad
        popfd
    }
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    present_all(0);
    for (n = 0; n < g_fade_steps; n++) {
        t = tick_now();
        steps = 0;
        *(WORD *)&steps = g_fade_steps;
        for (i = 0; i < 16; i++) {
            lo = i & 3;
            hi = i >> 2;
            a = OLD(r);
            b = NEW(r);
            g_pal_target[i].r = b > a ? b : a;
            a = OLD(g);
            b = NEW(g);
            g_pal_target[i].g = b > a ? b : a;
            a = OLD(b);
            b = NEW(b);
            g_pal_target[i].b = b > a ? b : a;
        }
        wait_since(t, 2);
        pal_apply();
    }
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        mov ecx, 64000
    drop_old:
        mov eax, [edi]
        mov edx, eax
        shr eax, 2
        and eax, 0x03030303
        and edx, 0x0C0C0C0C
        or eax, edx
        stosd
        loop drop_old
        popad
        popfd
    }
    mem_unlock(g_front_buffer);
    present_all(0);
    for (i = 0; i < 16; i++) {
        g_pal_target[i].r = g_pal_chr[i & 3].r;
        g_pal_target[i].g = g_pal_chr[i & 3].g;
        g_pal_target[i].b = g_pal_chr[i & 3].b;
    }
    pal_apply();
    buffer_copy(g_front_buffer, g_back_buffer);
    present_all(0);
    pal_copy(g_pal_target, g_pal_chr);
    pal_apply();
}
