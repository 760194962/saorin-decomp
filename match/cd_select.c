#include <windows.h>

int face_blink();
int input_get();
int input_reset();
int menu_draw();
int timer_passed();
int timer_start();
int wave_play();

extern int g_cd_left[];
extern int g_cd_top[];
extern int g_cd_right[];
extern int g_cd_bottom[];
extern int g_view_end;
extern int g_ok_pressed;
extern int g_client_w;
extern int g_client_h;
extern int g_mouse_y;
extern int g_mouse_x;
extern int g_state;
extern int g_cancel_pressed;
extern int g_screen_w;
extern int g_screen_h;
extern int g_menu_se_move;
extern int g_menu_se_ok;
extern int g_menu_se_cancel;
extern int g_view_cursor;

// FUNCTION 0x4290D0
int cd_select(int a1)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    unsigned char f;
    int h;
    unsigned char i;
    int k;
    int j;
    int l;
    int g;
    unsigned char m;

    input_reset(0);
    g_view_cursor = a1;
    j = g_view_cursor;
    k = j;
    g_ok_pressed = 0;
    g_cancel_pressed = 0;
    b = 0;
    e = b;
    h = e;
    d = h;
    l = g_screen_w * g_mouse_x / g_client_w;
    p = g_screen_h * g_mouse_y / g_client_h;
    g = 0;
    a = 0;
    while (1) {
        if (g_state == 9) {
            break;
        }
        face_blink();
        input_get((int)&i, (int)&f, (int)&m);
        l = g_screen_w * g_mouse_x / g_client_w;
        p = g_screen_h * g_mouse_y / g_client_h;
        if (g != l || a != p) {
            g = l;
            a = p;
            for (c = 0; c < 5; c++) {
                if (g_cd_left[c] <= l && (g_cd_right[c] >= l && (g_cd_top[c] <= p && g_cd_bottom[c] >= p))) {
                    k = c;
                    break;
                }
            }
            if (c == 5) {
                k = 10000;
            }
        }
        if (f & 32 && (!g_ok_pressed && (k < 5 && ((k || g_view_end != 1) && (k != 1 || g_view_end != 2))))) {
            g_ok_pressed = 1;
        }
        if (!(i & 32) && g_ok_pressed == 1) {
            g_ok_pressed = 0;
            if (k < 5 && ((k || g_view_end != 1) && (k != 1 || g_view_end != 2))) {
                wave_play(g_menu_se_ok, 0);
                break;
            }
        }
        if (m & 16) {
            g_cancel_pressed = 1;
        }
        if (!(i & 16) && g_cancel_pressed == 1) {
            g_cancel_pressed = 0;
            wave_play(g_menu_se_cancel, 0);
            k = 4;
            g_state = 9;
            break;
        }
        if (f & 1) {
            if (!d || timer_passed(500, d) == 1) {
                if (k >= 5) {
                    k = 2;
                } else if (k == 3) {
                    k = 0;
                } else if (k == 4) {
                    k = 2;
                } else if (!k) {
                    k = 3;
                } else if (k == 4) {
                    k = 2;
                } else {
                    k = 3;
                }
                wave_play(g_menu_se_move, 0);
                if (!d) {
                    timer_start((int)&d);
                }
            }
        } else {
            d = 0;
        }
        if (f & 4) {
            if (!h || timer_passed(500, h) == 1) {
                if (k >= 5) {
                    k = 2;
                } else if (k == 3) {
                    k = 0;
                } else if (k == 4) {
                    k = 2;
                } else if (!k) {
                    k = 3;
                } else if (k == 2) {
                    k = 4;
                } else {
                    k = 3;
                }
                wave_play(g_menu_se_move, 0);
                if (!h) {
                    timer_start((int)&h);
                }
            }
        } else {
            h = 0;
        }
        if (f & 8) {
            if (!e || timer_passed(500, e) == 1) {
                if (k >= 5) {
                    k = 2;
                } else if (k == 1 || k == 2) {
                    if (!--k && g_view_end == 1) {
                        k = 2;
                    }
                    if (k == 1 && g_view_end == 2) {
                        k = 0;
                    }
                } else if (!k) {
                    k = 2;
                } else if (k == 3) {
                    k = 4;
                } else if (k == 4) {
                    k = 3;
                }
                wave_play(g_menu_se_move, 0);
                if (!e) {
                    timer_start((int)&e);
                }
            }
        } else {
            e = 0;
        }
        if (f & 2) {
            if (!b || timer_passed(500, b) == 1) {
                if (k >= 5) {
                    k = 2;
                } else if (!k || k == 1) {
                    k++;
                    if (k == 1 && g_view_end == 2) {
                        k = 2;
                    }
                } else if (k == 2) {
                    k = 0;
                    if (!k && g_view_end == 1) {
                        k = 1;
                    }
                } else if (k == 3) {
                    k = 4;
                } else if (k == 4) {
                    k = 3;
                }
                wave_play(g_menu_se_move, 0);
                if (!b) {
                    timer_start((int)&b);
                }
            }
        } else {
            b = 0;
        }
        if (j != k) {
            j = k;
            g_view_cursor = k;
        }
        menu_draw();
    }
    return k;
}
