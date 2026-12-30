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
extern WORD     g_view_w, g_view_h;
extern volatile WORD g_window_w, g_window_h;
extern HPALETTE g_hpal;
void buffer_copy(HGLOBAL dst, HGLOBAL src);

// FUNCTION 0x406F40
void in_10(void)
{
    extern int q_2,q_1;
    int y;
    HDC dc;
    extern int q_3;
    int i;
    extern int q_4;
    int h;
    extern int q_6,q_5;
    DWORD t;

    pal_apply();
    dc = GetDC(g_hwnd);
    SelectPalette(dc, g_hpal, 0);
    RealizePalette(dc);
    g_lock = mem_lock(g_back_buffer);
    g_lock_bits = g_lock + 0x428;
    for (i = 1; i <= 16; i++) {
        t = tick_now();
        h = i * g_window_h / 16;
        y = (g_window_h - h) / 2;
        StretchDIBits(dc, 0, y, g_window_w, h, 0, 0, g_view_w, g_view_h,
                      g_lock_bits, (BITMAPINFO *)g_lock, DIB_PAL_COLORS, SRCCOPY);
        wait_since(t, 3);
    }
    mem_unlock(g_back_buffer);
    buffer_copy(g_front_buffer, g_back_buffer);
    present_all(0);
    ReleaseDC(g_hwnd, dc);
}
