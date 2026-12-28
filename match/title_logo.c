#include <windows.h>

int fade_in();
int fade_out();
int input_get();
int input_reset();
int map_draw();
int menu_data_free();
int menu_data_load();
int menu_draw();
int pak_load();
int pal_apply();
int pal_load();
int screen_clear();
int screen_flip_rows();
int screen_show();
int sprite_free();
int timer_passed();
int timer_start();
int title_draw_logo();
int title_draw_walkers();
int title_draw(void);
int title_draw_back(void);

extern int g_title_menu_on;
extern int g_title_mesh;
extern int g_title_start_on;
extern int g_menu_back_mem;
extern int g_menu_back_map;
extern int g_ex_spr_mem;
extern int g_ex_spr;
extern int g_ex_cip_mem;
extern int g_ex_cip;
extern int g_state;
extern int g_menu_back_cip_mem;
extern int g_menu_back_cip;
extern int g_title_back_x;
extern int g_title_back_y;

// FUNCTION 0x408920
int title_show(void)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    unsigned char f;

    g_title_mesh = 8;
    g_title_menu_on = 0;
    g_title_start_on = 1;
    a = 0;
    d = 0;
    fade_out(5);
    screen_clear();
    screen_show();
    if (g_menu_back_cip) {
        menu_data_free();
        a = 1;
    }
    if (pak_load("saorin01.pak", "saotcha.spr", 1, (int)&g_ex_spr_mem)) {
        g_ex_spr = GlobalLock(g_ex_spr_mem);
    }
    if (pak_load("saorin01.pak", "saotcha.cip", 1, (int)&g_ex_spr_mem + 8)) {
        g_ex_cip = GlobalLock(g_ex_cip_mem);
    }
    pal_load("saorin01.pak", "saotcha.c16");
    if (pak_load("saorin01.pak", "saorogo.mpi", 1, (int)&g_menu_back_mem)) {
        g_menu_back_map = GlobalLock(g_menu_back_mem);
    }
    if (pak_load("saorin01.pak", "saorogo.cip", 1, (int)&g_menu_back_cip_mem)) {
        g_menu_back_cip = GlobalLock(g_menu_back_cip_mem);
    }
    pal_load("saorin01.pak", "saorogo.c16");
    pal_apply();
    fade_out(0);
    title_draw();
    fade_in(5);
    input_reset(0);
    timer_start((int)&p);
    while (1) {
        input_get((int)&e, (int)&c, (int)&f);
        if (f & 16) {
            d = 1;
            break;
        }
        if (f & 32) {
            d = 1;
            break;
        }
        if (g_state == 9) {
            d = 1;
            break;
        }
        if (timer_passed(p, 2000) == 1) {
            break;
        }
        title_draw();
    }
    if (!d) {
        for (b = 0; b <= 32; b++) {
            input_get((int)&e, (int)&c, (int)&f);
            if (f & 16) {
                g_title_mesh = 0;
                d = 1;
                break;
            }
            if (f & 32) {
                g_title_mesh = 0;
                d = 1;
                break;
            }
            if (g_state == 9) {
                g_title_mesh = 0;
                d = 1;
                break;
            }
            title_draw();
            if ((b & 3) == 1) {
                g_title_mesh--;
            }
        }
    } else {
        g_title_mesh = 0;
    }
    title_draw();
    g_title_menu_on = 1;
    g_title_start_on = 1;
    input_reset(0);
    while (1) {
        input_get((int)&e, (int)&c, (int)&f);
        if (f & 16) {
            break;
        }
        if (f & 32) {
            break;
        }
        if (g_state == 9) {
            break;
        }
        title_draw();
    }
    fade_out(5);
    screen_clear();
    screen_show();
    sprite_free((int)&g_ex_spr_mem);
    if (g_menu_back_mem) {
        GlobalUnlock(g_menu_back_mem);
        GlobalFree(g_menu_back_mem);
        g_menu_back_mem = 0;
        g_menu_back_map = 0;
    }
    if (g_menu_back_cip_mem) {
        GlobalUnlock(g_menu_back_cip_mem);
        GlobalFree(g_menu_back_cip_mem);
        g_menu_back_cip_mem = 0;
        g_menu_back_cip = 0;
    }
    if (a == 1) {
        menu_data_load();
        fade_out(0);
        menu_draw();
        fade_in(5);
    }
}

// FUNCTION 0x408D31
int title_draw(void)
{
    if (!g_menu_back_map || !g_menu_back_cip) {
        return;
    }
    screen_clear();
    title_draw_back();
    title_draw_walkers();
    title_draw_logo();
    screen_flip_rows();
    screen_show();
}

// FUNCTION 0x408D79
int title_draw_back(void)
{
    map_draw(g_title_back_x, g_title_back_y, 0, 0, g_menu_back_map, g_menu_back_cip, 0);
    g_title_back_x++;
    g_title_back_y--;
    if (g_title_back_x == 32) {
        g_title_back_x = 0;
        g_title_back_y = 32;
    }
}
