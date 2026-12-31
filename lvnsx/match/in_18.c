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

#define OLD(c) (n >= g_fade_steps ? 0 : g_pal_before[lo].c * (g_fade_steps - n) / g_fade_steps)
#define NEW(c) (n < 0 ? 0 : g_pal_chr[hi].c * (n + 1) / g_fade_steps)

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8,p_9,p_10,p_11,p_12,p_13,p_14,p_15,p_16,p_17,p_18,p_19,p_20,p_21,p_22,p_23;
// FUNCTION 0x407650
void in_18(void)
{
    int   b;
    int   a;
    int   j;
    DWORD t;
    BYTE *dst;
    int   hi;
    int   lo;
    BYTE *src;
    int   n;

    for (j = 0; j < 16; j++) {
        g_pal_target[j].r = g_pal_before[j & 3].r;
        g_pal_target[j].g = g_pal_before[j & 3].g;
        g_pal_target[j].b = g_pal_before[j & 3].b;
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
        for (j = 0; j < 16; j++) {
            lo = j & 3;
            hi = j >> 2;
            a = OLD(r);
            b = NEW(r);
            g_pal_target[j].r = b > a ? b : a;
            a = OLD(g);
            b = NEW(g);
            g_pal_target[j].g = b > a ? b : a;
            a = OLD(b);
            b = NEW(b);
            g_pal_target[j].b = b > a ? b : a;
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
    for (n = 0; n < 16; n++) {
        g_pal_target[n].r = g_pal_chr[n & 3].r;
        g_pal_target[n].g = g_pal_chr[n & 3].g;
        g_pal_target[n].b = g_pal_chr[n & 3].b;
    }
    pal_apply();
    buffer_copy(g_front_buffer, g_back_buffer);
    present_all(0);
    pal_copy(g_pal_target, g_pal_chr);
    pal_apply();
}
