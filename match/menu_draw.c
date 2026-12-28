#include <windows.h>

extern int pad0, pad1, pad2, pad3, pad4, pad5, pad6, pad7, pad8, pad9, pad10, pad11;     // moves the symbols that follow in the compiler's memory

int map_draw();
int spr_draw();

extern int g_menu_back_x;
extern int g_menu_back_y;
extern int g_menu_back_map;
extern int g_menu_back_cip;
extern int g_menu_spr;
extern int g_menu_cip;
extern int g_text_key_wait;
extern int g_window_on;
extern int g_window_big;
extern int g_frame_on;
extern int g_button_x[];
extern int g_button_y[];
extern int g_menu_buttons_on;
extern int g_view_button_x[];
extern int g_view_button_y[];
extern int g_cd_button_x[];
extern int g_cd_button_y[];
extern int g_view_end;
extern int g_ok_pressed;
extern int g_view_buttons_on;
extern int g_view_cursor;

// FUNCTION 0x411270
int menu_draw_back(void)
{
    map_draw(g_menu_back_x, g_menu_back_y, 0, 0, g_menu_back_map, g_menu_back_cip, 0);
    g_menu_back_x++;
    g_menu_back_y--;
    if (g_menu_back_x == 640) {
        g_menu_back_x = 0;
        g_menu_back_y = 640;
    }
}

// FUNCTION 0x4112D1
int menu_draw_title(void)
{
    int p;
    int a;
    int b;

    p = g_menu_spr;
    if ((unsigned)*(int *)p > 3) {
        a = *(int *)(p + 16);
        b = (unsigned)a / 2 * 2 + g_menu_spr;
        spr_draw(384, 16, b, 0, 0, g_menu_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
}

// FUNCTION 0x411342
int menu_draw_window(void)
{
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int g;
    int p;

    if (!g_window_on) {
        return;
    }
    p = g_menu_spr;
    if (!g_window_big) {
        g = 1;
        b = 16;
        d = 272;
        c = 208;
        f = 432;
    } else {
        g = 2;
        b = 16;
        d = 80;
        c = 208;
        f = 432;
    }
    if ((unsigned)*(int *)p > g) {
        a = *(int *)(p + g * 4 + 4);
        e = (unsigned)a / 2 * 2 + g_menu_spr;
        spr_draw(b, d, e, 0, 0, g_menu_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
    if (g_text_key_wait == 1 && (unsigned)*(int *)p > 17) {
        a = *(int *)(p + 72);
        e = (unsigned)a / 2 * 2 + g_menu_spr;
        spr_draw(c, f, e, 0, 0, g_menu_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
}

// FUNCTION 0x41148D
int menu_draw_frame(void)
{
    int p;
    int a;
    int b;

    if (!g_frame_on) {
        return;
    }
    p = g_menu_spr;
    if ((unsigned)*(int *)p > 13) {
        a = *(int *)(p + 56);
        b = (unsigned)a / 2 * 2 + g_menu_spr;
        spr_draw(16, 16, b, 0, 0, g_menu_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
}

// FUNCTION 0x41150D
int menu_draw_buttons(int a1)
{
    int p;
    int a;
    int b;
    int c;

    if (!g_menu_buttons_on) {
        return;
    }
    p = g_menu_spr;
    for (b = 0; b < a1; b++) {
        if ((unsigned)*(int *)p > 0) {
            a = *(int *)(p + 4);
            c = (unsigned)a / 2 * 2 + g_menu_spr;
            spr_draw(g_button_x[b], g_button_y[b], c, 0, 0, g_menu_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
        }
    }
}

// FUNCTION 0x4117BC
int view_draw_buttons(void)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;

    if (!g_view_buttons_on) {
        return;
    }
    if (g_view_buttons_on == 1) {
        a = g_menu_spr;
        for (c = 0; c < 4; c++) {
            p = 0;
            if (!c && g_view_end == 1) {
                p = 1;
            }
            if (c == 1 && g_view_end == 2) {
                p = 1;
            }
            if (!p) {
                if (c == g_view_cursor) {
                    if (g_ok_pressed == 1) {
                        d = 2;
                    } else {
                        d = 0;
                    }
                } else {
                    d = 1;
                }
                if ((unsigned)(d + 14) < *(int *)a) {
                    b = *(int *)(a + d * 4 + 60);
                    e = (unsigned)b / 2 * 2 + g_menu_spr;
                    spr_draw(g_view_button_x[c], g_view_button_y[c], e, 0, 0, g_menu_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
                }
            }
        }
        return;
    }
    if (g_view_buttons_on == 2) {
        a = g_menu_spr;
        for (c = 0; c < 5; c++) {
            p = 0;
            if (!c && g_view_end == 1) {
                p = 1;
            }
            if (c == 1 && g_view_end == 2) {
                p = 1;
            }
            if (!p) {
                if (c == g_view_cursor) {
                    if (g_ok_pressed == 1) {
                        d = 2;
                    } else {
                        d = 0;
                    }
                } else {
                    d = 1;
                }
                if ((unsigned)(d + 14) < *(int *)a) {
                    b = *(int *)(a + d * 4 + 60);
                    e = (unsigned)b / 2 * 2 + g_menu_spr;
                    spr_draw(g_cd_button_x[c], g_cd_button_y[c], e, 0, 0, g_menu_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
                }
            }
        }
    }
}
