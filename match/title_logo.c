#include <windows.h>

typedef struct {
    int spr_mem;
    int spr;
    int cip_mem;
    int cip;
} SPRITE;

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
int spr_draw();
int rnd();
int title_draw(void);
int title_draw_back(void);

extern int g_title_menu_on;
extern int g_title_mesh;
extern int g_title_start_on;
extern int g_menu_back_mem;
extern int g_menu_back_map;
extern SPRITE g_ex[];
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
    if (pak_load("saorin01.pak", "saotcha.spr", 1, (int)&g_ex[0])) {
        g_ex[0].spr = GlobalLock(g_ex[0].spr_mem);
    }
    if (pak_load("saorin01.pak", "saotcha.cip", 1, (int)&g_ex[0].cip_mem)) {
        g_ex[0].cip = GlobalLock(g_ex[0].cip_mem);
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
    sprite_free((int)&g_ex[0]);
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

extern int pad20, pad21, pad22;     // moves the symbols that follow in the compiler's memory
extern int g_walk0_right[];
extern int g_walk0_left[];
extern int g_walk1_right[];
extern int g_walk1_left[];
extern int g_walk2_right[];
extern int g_walk2_left[];
extern int g_walk3_right[];
extern int g_walk3_left[];
extern int g_walk_dir[];
extern int g_walk3_dir;
extern int g_walk_cel[];
extern int g_walk3_cel;
extern int g_walk_wait[];
extern int g_walk3_wait;
extern int g_walk_step[];
extern int g_walk3_step;
extern int g_walk_x[];
extern int g_walk3_x;
extern int g_walk_y[];
extern int g_walk3_y;

// FUNCTION 0x408DD7
int title_draw_walkers(void)
{
    int p;
    int a;
    int b;
    int c;

    for (b = 0; b < 4; b++) {
        if (!g_walk_dir[b] && (b != 3 && (b != 2 || !g_walk3_dir))) {
            g_walk_y[b] = 350;
            g_walk_wait[b] = (unsigned)rnd(2) % 200 + 30;
            g_walk_step[b] = 0;
            g_walk_cel[b] = 10000;
            if ((unsigned)((unsigned)rnd(2) % 100) < 50) {
                g_walk_x[b] = -60;
                g_walk_dir[b] = 1;
            } else {
                g_walk_x[b] = 700;
                g_walk_dir[b] = 2;
            }
            if (b == 2) {
                g_walk3_dir = g_walk_dir[b];
                g_walk3_wait = g_walk_wait[b] + 80;
                g_walk3_step = g_walk_step[b];
                g_walk3_cel = g_walk_cel[b];
                g_walk3_x = g_walk_x[b];
                g_walk3_y = g_walk_y[b];
            }
        }
        g_walk_wait[b]--;
        if (g_walk_wait[b] <= 0 && g_walk_dir[b]) {
            if (g_walk_dir[b] == 1) {
                switch (b) {
                case 0:
                    g_walk_x[b] += 8;
                    g_walk_cel[b] = g_walk0_right[g_walk_step[b]];
                    g_walk_step[b]++;
                    if (g_walk_step[b] == 6) {
                        g_walk_step[b] = 0;
                    }
                    break;
                case 1:
                    g_walk_x[b] += 2;
                    g_walk_cel[b] = g_walk1_right[g_walk_step[b]];
                    g_walk_step[b]++;
                    if (g_walk_step[b] == 10) {
                        g_walk_step[b] = 0;
                    }
                    break;
                case 2:
                    g_walk_x[b] += 3;
                    g_walk_cel[b] = g_walk2_right[g_walk_step[b]];
                    g_walk_step[b]++;
                    if (g_walk_step[b] == 12) {
                        g_walk_step[b] = 0;
                    }
                    break;
                case 3:
                    g_walk_x[b] += 4;
                    g_walk_cel[b] = g_walk3_right[g_walk_step[b]];
                    g_walk_step[b]++;
                    if (g_walk_step[b] == 6) {
                        g_walk_step[b] = 0;
                    }
                    break;
                }
            } else {
                switch (b) {
                case 0:
                    g_walk_x[b] -= 8;
                    g_walk_cel[b] = g_walk0_left[g_walk_step[b]];
                    g_walk_step[b]++;
                    if (g_walk_step[b] == 6) {
                        g_walk_step[b] = 0;
                    }
                    break;
                case 1:
                    g_walk_x[b] -= 2;
                    g_walk_cel[b] = g_walk1_left[g_walk_step[b]];
                    g_walk_step[b]++;
                    if (g_walk_step[b] == 10) {
                        g_walk_step[b] = 0;
                    }
                    break;
                case 2:
                    g_walk_x[b] -= 3;
                    g_walk_cel[b] = g_walk2_left[g_walk_step[b]];
                    g_walk_step[b]++;
                    if (g_walk_step[b] == 12) {
                        g_walk_step[b] = 0;
                    }
                    break;
                case 3:
                    g_walk_x[b] -= 4;
                    g_walk_cel[b] = g_walk3_left[g_walk_step[b]];
                    g_walk_step[b]++;
                    if (g_walk_step[b] == 10) {
                        g_walk_step[b] = 0;
                    }
                    break;
                }
            }
        }
    }
    p = g_ex[0].spr;
    for (b = 3; b >= 0; b--) {
        if (g_walk_dir[b] && (unsigned)g_walk_cel[b] < *(int *)p) {
            a = *(int *)(p + g_walk_cel[b] * 4 + 4);
            c = (int)g_ex[0].spr + ((unsigned)a >> 1) * 2;
            spr_draw(g_walk_x[b], g_walk_y[b], c, 0, 0, g_ex[0].cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
        }
    }
    for (b = 0; b < 4; b++) {
        if (g_walk_x[b] >= 730 || g_walk_x[b] <= -100) {
            g_walk_dir[b] = 0;
        }
    }
}

extern int pad40;     // moves the symbols that follow in the compiler's memory
extern int g_mesh;

// FUNCTION 0x40938D
int title_draw_logo(void)
{
    int p;
    int a;
    int b;
    int c;

    if (!g_ex[0].spr || !g_ex[0].cip) {
        return;
    }
    if (g_title_mesh >= 9) {
        g_title_mesh = 0;
    }
    b = g_title_mesh * 256 + (int)&g_mesh;
    p = g_ex[0].spr;
    if ((unsigned)*(int *)p > 0) {
        a = *(int *)(p + 4);
        c = (int)g_ex[0].spr + ((unsigned)a >> 1) * 2;
        spr_draw(320, 110, c, 0, 0, g_ex[0].cip, 0, 0, 0, 0, 0, 0, 0, -1, 0, b);
    }
    if (g_title_start_on == 1 && (unsigned)*(int *)p > 23) {
        a = *(int *)(p + 96);
        c = (int)g_ex[0].spr + ((unsigned)a >> 1) * 2;
        spr_draw(430, 445, c, 0, 0, g_ex[0].cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
    if (g_title_menu_on == 1 && (unsigned)*(int *)p > 24) {
        a = *(int *)(p + 100);
        c = (int)g_ex[0].spr + ((unsigned)a >> 1) * 2;
        spr_draw(320, 220, c, 0, 0, g_ex[0].cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
}
