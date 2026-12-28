#include <windows.h>

int mem_copy();

extern unsigned char g_in_level;
extern unsigned char g_in_held;
extern unsigned char g_in_trigger;
extern int g_area_right_top;
extern int g_area_upright_top;
extern int g_area_right_left;
extern int g_area_downleft_top;
extern int g_key_sem;
extern int g_in_ok_state;
extern int g_in_up_state[];
extern int g_area_downleft_bottom;
extern int g_area_upleft_right;
extern int g_area_downright_top;
extern int g_area_downleft_right;
extern int g_mouse_y;
extern int g_in_down_release;
extern char g_key_lbutton;
extern char g_key_rbutton;
extern char g_key_back;
extern char g_key_return;
extern char g_key_space;
extern char g_key_left;
extern char g_key_up;
extern char g_key_right;
extern char g_key_down;
extern char g_key_x;
extern char g_key_z;
extern char g_key_pad2;
extern char g_key_pad4;
extern char g_key_pad6;
extern char g_key_pad8;
extern int g_area_down_bottom;
extern int g_in_down_state;
extern int g_area_down_right;
extern int g_area_right_bottom;
extern int g_area_downright_bottom;
extern int g_keys;
extern int g_area_upright_bottom;
extern int g_area_downright_left;
extern int g_area_left_bottom;
extern int g_area_up_bottom;
extern int g_in_cancel_state;
extern int g_area_upleft_left;
extern int g_area_upright_right;
extern int g_area_downright_right;
extern int g_area_downleft_left;
extern int g_area_upleft_bottom;
extern int g_area_left_top;
extern int g_in_right_state;
extern int g_in_left_release;
extern int g_area_left_left;
extern int g_area_up_left;
extern int g_in_left_state;
extern int g_in_right_release;
extern int g_in_ok_release;
extern int g_area_down_left;
extern int g_area_on;
extern int g_area_up_right;
extern int g_in_up_release[];
extern int g_area_upright_left;
extern int g_area_down_top;
extern int g_area_right_right;
extern int g_area_upleft_top;
extern int g_in_cancel_release;
extern int g_area_up_top;
extern int g_mouse_x;
extern int g_area_left_right;
extern int g_in_unused[];
extern int g_in_mode;

// FUNCTION 0x425B30
int key_down(unsigned char a1)
{
    if (GetAsyncKeyState(a1)) {
        return 1;
    }
    return 0;
}

// FUNCTION 0x425B63
int input_update(void)
{
    WaitForSingleObject(g_key_sem, -1);
    GetKeyboardState((int)&g_keys);
    if (g_key_lbutton & 128) {
        if (g_area_on == 1) {
            if (g_area_up_left <= g_mouse_x && (g_area_up_right >= g_mouse_x && (g_area_up_top <= g_mouse_y && g_area_up_bottom >= g_mouse_y))) {
                g_key_up = g_key_up | -128;
            } else if (g_area_down_left <= g_mouse_x && (g_area_down_right >= g_mouse_x && (g_area_down_top <= g_mouse_y && g_area_down_bottom >= g_mouse_y))) {
                g_key_down = g_key_down | -128;
            } else if (g_area_left_left <= g_mouse_x && (g_area_left_right >= g_mouse_x && (g_area_left_top <= g_mouse_y && g_area_left_bottom >= g_mouse_y))) {
                g_key_left = g_key_left | -128;
            } else if (g_area_right_left <= g_mouse_x && (g_area_right_right >= g_mouse_x && (g_area_right_top <= g_mouse_y && g_area_right_bottom >= g_mouse_y))) {
                g_key_right = g_key_right | -128;
            } else if (g_area_upleft_left <= g_mouse_x && (g_area_upleft_right >= g_mouse_x && (g_area_upleft_top <= g_mouse_y && g_area_upleft_bottom >= g_mouse_y))) {
                g_key_up = g_key_up | -128;
                g_key_left = g_key_left | -128;
            } else if (g_area_upright_left <= g_mouse_x && (g_area_upright_right >= g_mouse_x && (g_area_upright_top <= g_mouse_y && g_area_upright_bottom >= g_mouse_y))) {
                g_key_up = g_key_up | -128;
                g_key_right = g_key_right | -128;
            } else if (g_area_downleft_left <= g_mouse_x && (g_area_downleft_right >= g_mouse_x && (g_area_downleft_top <= g_mouse_y && g_area_downleft_bottom >= g_mouse_y))) {
                g_key_down = g_key_down | -128;
                g_key_left = g_key_left | -128;
            } else if (g_area_downright_left <= g_mouse_x && (g_area_downright_right >= g_mouse_x && (g_area_downright_top <= g_mouse_y && g_area_downright_bottom >= g_mouse_y))) {
                g_key_down = g_key_down | -128;
                g_key_right = g_key_right | -128;
            }
        }
        g_key_return = g_key_return | -128;
    }
    if (g_key_rbutton & 128) {
        g_key_back = g_key_back | -128;
    }
    if (g_key_up & 128 || g_key_pad8 & 128) {
        g_in_level = g_in_level | 1;
    } else {
        g_in_level = g_in_level & ~1;
    }
    if (g_key_down & 128 || g_key_pad2 & 128) {
        g_in_level = g_in_level | 4;
    } else {
        g_in_level = g_in_level & -5;
    }
    if (g_key_left & 128 || g_key_pad4 & 128) {
        g_in_level = g_in_level | 8;
    } else {
        g_in_level = g_in_level & -9;
    }
    if (g_key_right & 128 || g_key_pad6 & 128) {
        g_in_level = g_in_level | 2;
    } else {
        g_in_level = g_in_level & -3;
    }
    if (g_key_back & 128 || g_key_z & 128) {
        g_in_level = g_in_level | 16;
    } else {
        g_in_level = g_in_level & -17;
    }
    if (g_key_return & 128 || (g_key_space & 128 || g_key_x & 128)) {
        g_in_level = g_in_level | 32;
    } else {
        g_in_level = g_in_level & -33;
    }
    if (g_key_up & 128 || g_key_pad8 & 128) {
        g_in_held = g_in_held | 1;
        g_in_up_release[0] = 0;
    } else {
        g_in_up_release[0] = 1;
    }
    if (g_key_down & 128 || g_key_pad2 & 128) {
        g_in_held = g_in_held | 4;
        g_in_down_release = 0;
    } else {
        g_in_down_release = 1;
    }
    if (g_key_left & 128 || g_key_pad4 & 128) {
        g_in_held = g_in_held | 8;
        g_in_left_release = 0;
    } else {
        g_in_left_release = 1;
    }
    if (g_key_right & 128 || g_key_pad6 & 128) {
        g_in_held = g_in_held | 2;
        g_in_right_release = 0;
    } else {
        g_in_right_release = 1;
    }
    if (g_key_back & 128 || g_key_z & 128) {
        g_in_held = g_in_held | 16;
        g_in_cancel_release = 0;
    } else {
        g_in_cancel_release = 1;
    }
    if (g_key_return & 128 || (g_key_space & 128 || g_key_x & 128)) {
        g_in_held = g_in_held | 32;
        g_in_ok_release = 0;
    } else {
        g_in_ok_release = 1;
    }
    if (g_key_up & 128 || g_key_pad8 & 128) {
        if (!g_in_up_state[0]) {
            g_in_trigger = g_in_trigger | 1;
            g_in_up_state[0] = 1;
        }
    } else if (g_in_up_state[0] == 2) {
        g_in_up_state[0] = 0;
    }
    if (g_key_down & 128 || g_key_pad2 & 128) {
        if (!g_in_down_state) {
            g_in_trigger = g_in_trigger | 4;
            g_in_down_state = 1;
        }
    } else if (g_in_down_state == 2) {
        g_in_down_state = 0;
    }
    if (g_key_left & 128 || g_key_pad4 & 128) {
        if (!g_in_left_state) {
            g_in_trigger = g_in_trigger | 8;
            g_in_left_state = 1;
        }
    } else if (g_in_left_state == 2) {
        g_in_left_state = 0;
    }
    if (g_key_right & 128 || g_key_pad6 & 128) {
        if (!g_in_right_state) {
            g_in_trigger = g_in_trigger | 2;
            g_in_right_state = 1;
        }
    } else if (g_in_right_state == 2) {
        g_in_right_state = 0;
    }
    if (g_key_back & 128 || g_key_z & 128) {
        if (!g_in_cancel_state) {
            g_in_trigger = g_in_trigger | 16;
            g_in_cancel_state = 1;
        }
    } else if (g_in_cancel_state == 2) {
        g_in_cancel_state = 0;
    }
    if (g_key_return & 128 || (g_key_space & 128 || g_key_x & 128)) {
        if (!g_in_ok_state) {
            g_in_trigger = g_in_trigger | 32;
            g_in_ok_state = 1;
        }
    } else if (g_in_ok_state == 2) {
        g_in_ok_state = 0;
    }
    ReleaseSemaphore(g_key_sem, 1, 0);
}

// FUNCTION 0x426448
int input_get(int a1, int a2, int a3)
{
    int p;

    WaitForSingleObject(g_key_sem, -1);
    *(char *)a1 = g_in_level;
    *(char *)a2 = *(char *)&g_in_held;
    *(char *)a3 = g_in_trigger;
    if (g_in_up_release[0]) {
        g_in_held = g_in_held & -2;
        g_in_up_release[0] = 0;
    }
    if (g_in_down_release) {
        g_in_held = g_in_held & -5;
        g_in_down_release = 0;
    }
    if (g_in_left_release) {
        g_in_held = g_in_held & -9;
        g_in_left_release = 0;
    }
    if (g_in_right_release) {
        g_in_held = g_in_held & -3;
        g_in_right_release = 0;
    }
    if (g_in_cancel_release) {
        g_in_held = g_in_held & -17;
        g_in_cancel_release = 0;
    }
    if (g_in_ok_release) {
        g_in_held = g_in_held & -33;
        g_in_ok_release = 0;
    }
    g_in_trigger = 0;
    for (p = 0; p < 8; p++) {
        if (g_in_up_state[p] == 1) {
            g_in_up_state[p] = 2;
        }
    }
    ReleaseSemaphore(g_key_sem, 1, 0);
}

// FUNCTION 0x4265B4
int input_reset(int a1)
{
    int p;

    WaitForSingleObject(g_key_sem, -1);
    g_in_level = 0;
    g_in_held = 0;
    g_in_trigger = 0;
    for (p = 0; p < 8; p++) {
        g_in_unused[p] = 0;
        g_in_up_release[p] = 0;
        g_in_up_state[p] = 0;
    }
    g_area_on = a1;
    ReleaseSemaphore(g_key_sem, 1, 0);
}

// FUNCTION 0x426645
int input_set_areas(int a1)
{
    WaitForSingleObject(g_key_sem, -1);
    mem_copy((int)&g_area_up_left, a1, 128);
    ReleaseSemaphore(g_key_sem, 1, 0);
}

// FUNCTION 0x426684
int nop_426684(void)
{
}

// FUNCTION 0x42668F
int nop_42668f(void)
{
}

// FUNCTION 0x42669A
int input_exit(void)
{
}

// FUNCTION 0x4266A5
int input_set_mode(int a1)
{
    g_in_mode = a1;
}
