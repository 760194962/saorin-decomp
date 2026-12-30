#include "match.h"

extern RECT g_dirty_window;
extern WORD g_view_w, g_view_h;
extern volatile WORD g_window_w, g_window_h;
extern HWND g_hwnd;

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8;
// FUNCTION 0x40C460
void present_all(RECT *r)
{
    if (r == 0) {
        InvalidateRect(g_hwnd, 0, 0);
    } else {
        if (r->left >= r->right || r->bottom <= r->top)
            return;
        g_dirty_window.left = r->left * g_window_w / g_view_w;
        g_dirty_window.top = r->top * g_window_h / g_view_h;
        g_dirty_window.right = r->right * g_window_w / g_view_w + 1;
        g_dirty_window.bottom = r->bottom * g_window_h / g_view_h + 1;
        InvalidateRect(g_hwnd, &g_dirty_window, 0);
        r->left = 640;
        r->top = 400;
        r->right = 0;
        r->bottom = 0;
    }
    UpdateWindow(g_hwnd);
}
