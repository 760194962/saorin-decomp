#include "match.h"
#include "state.h"

typedef struct { BYTE r, g, b, f; } Pal;

/* The picture disappears from the edges into a shrinking circle: everything outside is filled with colour 16, a black one */

extern Pal g_pal_now[];
void  pal_apply(void), trans_cut(void);
void  present_all(RECT *r);
DWORD tick_now(void);
void  wait_since(DWORD t, short n);
short sin_half_deg(short a), cos_half_deg(short a);
void  rect_fill(HGLOBAL dib, short x0, short y0, short x1, short y1, WORD col);
void  screen_clear_front(HGLOBAL h), buffer_clear(HGLOBAL h);

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8,p_9,p_10,p_11,p_12,p_13,p_14,p_15;
// FUNCTION 0x40FFA0
void out_13(void)
{
    extern int q_5,q_4,q_3,q_2,q_1;
    short n;
    extern int q_7,q_6;
    DWORD x;
    DWORD r;
    extern int q_8;
    DWORD y;
    extern int q_13,q_12,q_11,q_10,q_9;
    WORD first;
    short i;
    extern int q_14;
    DWORD start;
    extern int q_19,q_18,q_17,q_16,q_15;
    DWORD x0;
    DWORD y0;

    trans_cut();
    present_all(0);
    for (i = 16; i < 32; i++)
        g_pal_now[i].r = g_pal_now[i].g = g_pal_now[i].b = 0;
    mem_lock(g_front_buffer);
    pal_apply();
    for (n = 63; n > 0; n -= 2) {
        start = tick_now();
        r = n * 6;
        x0 = sin_half_deg(0) * r >> 15;
        if (x0 > 320)
            x0 = 320;
        y0 = cos_half_deg(0) * r >> 15;
        if (y0 > 200)
            y0 = 200;
        first = 1;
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
                    if (first == 1) {
                        first = 0;
                        if (y0 < 200) {
                            rect_fill(g_front_buffer, 0, 0, 639, (short)(199 - y0), 16);
                            rect_fill(g_front_buffer, 0, (short)(y0 + 200), 639, 399, 16);
                        }
                    }
                    if (x0 < 320) {
                        rect_fill(g_front_buffer, 0, (short)(200 - y0), (short)(319 - x0), (short)(199 - y), 16);
                        rect_fill(g_front_buffer, 0, (short)(y + 200), (short)(319 - x0), (short)(y0 + 199), 16);
                        rect_fill(g_front_buffer, (short)(x0 + 320), (short)(200 - y0), 639, (short)(199 - y), 16);
                        rect_fill(g_front_buffer, (short)(x0 + 320), (short)(y + 200), 639, (short)(y0 + 199), 16);
                    }
                }
                x0 = x;
                y0 = y;
            }
        }
        wait_since(start, 1);
        present_all(0);
    }
    mem_unlock(g_front_buffer);
    screen_clear_front(g_front_buffer);
    buffer_clear(g_back_buffer);
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.chr2_r = g_state.chr2_c = g_state.chr2_l = 0xFF;
}
