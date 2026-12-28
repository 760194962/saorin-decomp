#include <windows.h>

int fade_in();
int fade_out();
int input_get();
int input_reset();
int layer_clear();
int layer_create();
int layer_free();
int map_draw();
int menu_data_free();
int menu_data_load();
int menu_draw();
int menu_set_page();
int menu_text_init();
int pak_load();
int pal_apply();
int pal_load();
int screen_clear();
int screen_flip_rows();
int screen_put_layer();
int screen_show();
int text_step();
int manual_draw(void);
int manual_page(int a1, int a2, int a3, int a4);

extern int g_manual_cip;
extern int g_manual_back_map;
extern int g_manual_cip_mem;
extern int g_state;
extern int g_manual_back_mem;
extern int g_layer_show;
extern int g_layer_x;
extern int g_layer_y;
extern int g_layer_data;
extern int g_redraw;
extern int g_manual_text[];
extern int g_text_key_wait;

// FUNCTION 0x4269A0
int manual_show(int a1)
{
    int p;
    int a;

    g_state = 11;
    fade_out(5);
    screen_clear();
    screen_show();
    menu_data_free();
    if (pak_load("saorin01.pak", "saomanu.mpi", 1, (int)&g_manual_back_mem)) {
        g_manual_back_map = GlobalLock(g_manual_back_mem);
    }
    if (pak_load("saorin01.pak", "saomanu.cip", 1, (int)&g_manual_cip_mem)) {
        g_manual_cip = GlobalLock(g_manual_cip_mem);
    }
    pal_load("saorin01.pak", "saomanu.c16");
    pal_load("saorin01.pak", "saosys.c16");
    pal_apply();
    fade_out(0);
    layer_create(640, 480, 0);
    g_layer_x = 0;
    g_layer_y = 0;
    g_layer_show = 1;
    manual_draw();
    fade_in(5);
    manual_page(0, 10, 10, 1);
    switch (a1) {
    case 0:
        p = 1;
        for (a = 10; a <= 15; a++) {
            if (manual_page(a, 10, 10, 1) == 1) {
                if (a > 10) {
                    a -= 2;
                } else {
                    a--;
                }
            }
        }
        break;
    case 1:
        p = 3;
        for (a = 1; a <= 6; a++) {
            if (manual_page(a, 10, 10, 1) == 1) {
                if (a > 1) {
                    a -= 2;
                } else {
                    a--;
                }
            }
        }
        break;
    case 2:
        p = 4;
        for (a = 20; a <= 27; a++) {
            if (manual_page(a, 10, 10, 1) == 1) {
                if (a > 20) {
                    a -= 2;
                } else {
                    a--;
                }
            }
        }
        break;
    }
    if (g_manual_back_mem) {
        GlobalUnlock(g_manual_back_mem);
        GlobalFree(g_manual_back_mem);
        g_manual_back_mem = 0;
        g_manual_back_map = 0;
    }
    if (g_manual_cip_mem) {
        GlobalUnlock(g_manual_cip_mem);
        GlobalFree(g_manual_cip_mem);
        g_manual_cip_mem = 0;
        g_manual_cip = 0;
    }
    fade_out(5);
    screen_clear();
    screen_show();
    layer_free(0);
    menu_data_load();
    menu_text_init();
    menu_set_page(p);
    fade_out(0);
    menu_draw();
    fade_in(5);
    g_state = 10;
}

// FUNCTION 0x426CC6
int manual_draw(void)
{
    if (g_state == 9) {
        return;
    }
    screen_clear();
    if (g_manual_back_map) {
        if (g_manual_cip) {
            map_draw(0, 0, 0, 0, g_manual_back_map, g_manual_cip, 0);
        }
    }
    if (g_layer_show == 1 && g_layer_data) {
        screen_put_layer(g_layer_x, g_layer_y, 0, 0, g_layer_data);
    }
    screen_flip_rows();
    screen_show();
}

// FUNCTION 0x426D62
int manual_wait(void)
{
    int p;
    int a;
    int b;
    unsigned char c;

    if (g_state == 9) {
        return;
    }
    layer_clear(0);
    manual_draw();
    input_reset(0);
    p = 1;
    while (1) {
        if (g_state == 9) {
            return;
        }
        input_get((int)&b, (int)&a, (int)&c);
        if (c & 32) {
            return;
        }
        if (g_redraw == 1) {
            g_redraw = 0;
            p = 1;
        }
        if (p == 1) {
            p = 0;
            manual_draw();
        }
    }
}

// FUNCTION 0x426E13
int manual_page(int a1, int a2, int a3, int a4)
{
    int p;
    int a;
    int b;
    int c;
    unsigned char d;

    g_text_key_wait = 0;
    if (g_state == 9) {
        return 0;
    }
    if (a4 == 1) {
        layer_clear(0);
    }
    a = g_manual_text[a1];
    text_step(a, a2, a3, 0, 0);
    manual_draw();
    input_reset(0);
    p = 1;
    while (1) {
        if (g_state == 9) {
            return 0;
        }
        input_get((int)&c, (int)&b, (int)&d);
        if (d & 32) {
            return 0;
        } else if (d & 16) {
            return 1;
        }
        if (g_redraw == 1) {
            g_redraw = 0;
            p = 1;
        }
        if (p == 1) {
            p = 0;
            manual_draw();
        }
    }
}
