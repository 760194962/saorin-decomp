#include "match3.h"

extern WORD  g_rand_state;
extern HWND  g_hwnd;
extern WORD  g_window_mode;
extern short g_menu_height;
extern WORD  g_mouse_x, g_mouse_y;

DWORD tick(void);
void  rect_expand(RECT *r, int left, int top, int right, int bottom);

#define DIB_PIXELS 0x428

extern int ctx_random_byte_0,ctx_random_byte_1,ctx_random_byte_2,ctx_random_byte_3,ctx_random_byte_4,ctx_random_byte_5,ctx_random_byte_6,ctx_random_byte_7,ctx_random_byte_8,ctx_random_byte_9,ctx_random_byte_10,ctx_random_byte_11,ctx_random_byte_12;
// FUNCTION 0x40BCA0
WORD random_byte(WORD mode)
{
    WORD r, b, t;

    if (mode == 2) {
        r = g_rand_state;
        b = ((r & 0x8000) != 0) ^ ((r & 0x10) != 0);
        r = (r << 1) + b;
        if (b & 1)
            r &= 0xFF7F;
        else
            r |= 0x80;
    } else {
        t = (WORD)GetTickCount();
        r = t;
        if (mode == 1)
            r = g_rand_state ^ t;
    }
    g_rand_state = r;
    return ((r >> 8) ^ r) & 0xFF;
}
