#include "match.h"

extern BYTE g_keys, g_keys_old, g_keys_hit;
extern WORD g_input_flags;

// FUNCTION 0x40BD20
void input_poll(void)
{
    BYTE k;

    if (GetFocus() == g_hwnd) {
        k = 0;
        if (HIWORD(GetAsyncKeyState(VK_UP)))
            k |= 1;
        if (HIWORD(GetAsyncKeyState(VK_RIGHT)))
            k |= 2;
        if (HIWORD(GetAsyncKeyState(VK_DOWN)))
            k |= 4;
        if (HIWORD(GetAsyncKeyState(VK_LEFT)))
            k |= 8;
        if (HIWORD(GetAsyncKeyState(VK_SPACE)))
            k |= 0x40;
        if (HIWORD(GetAsyncKeyState(VK_RETURN)))
            k |= 0x20;
        if (HIWORD(GetAsyncKeyState(VK_ESCAPE)))
            k |= 0x10;
        if (HIWORD(GetAsyncKeyState(VK_HOME)))
            k |= 0x10;
        g_keys = k;
        g_keys_hit = ~g_keys_old & k;
        g_keys_old = k;
        g_input_flags |= g_keys_hit;
    }
}
