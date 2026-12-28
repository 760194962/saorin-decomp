#include <windows.h>

int cd_play();
int cd_stop();
int draw_line();
int fade_in_white();
int fade_out();
int fade_out_white();
int input_get();
int input_reset();
int pal_apply();
int pal_get();
int pal_set();
int pic_draw_all();
int pic_free();
int pic_load();
int screen_clear();
int screen_flip_rows();
int screen_show();
int timer_passed();
int timer_start();
int leaf_logo_check_skip(int a1);
int leaf_logo_color(int a1, int a2);
int leaf_logo_wait(int a1, int a2);

extern int g_hwnd;
extern char g_clear_color;
extern int g_pic_opaque;
extern int g_pic_show;
extern int g_pic_x;
extern int g_pic_y;
extern int g_pic_data;
extern short g_leaf_step[];
extern short g_leaf_step_g[];
extern short g_leaf_step_b[];
extern int g_state;

// FUNCTION 0x418890
int leaf_logo(void)
{
    int p;
    int a;
    int b;
    int c;
    char d[8];
    int e[14];
    int f;
    int g;
    int h;
    char i[64];

    g = 0;
    fade_out(5);
    screen_clear();
    screen_show();
    pic_load("rogo.pak", "leafrogo.grp", 0);
    g_pic_show = 1;
    g_pic_opaque = 0;
    if (g_pic_data) {
        f = g_pic_data;
        p = *(unsigned short *)f;
        a = *(unsigned short *)(f + 2);
    }
    if (p > 640) {
        g_pic_x = -(p - 640 >> 1);
    } else {
        g_pic_x = 640 - p >> 1;
    }
    if (a > 480) {
        g_pic_y = 0;
    } else {
        g_pic_y = 480 - a >> 1;
    }
    for (b = 0; b < 16; b++) {
        pal_get((int)e + b * 4, b + 16);
    }
    leaf_logo_check_skip((int)&g);
    if (!g) {
        fade_out(0);
    }
    leaf_logo_check_skip((int)&g);
    if (!g) {
        for (b = 0; b < 16; b++) {
            i[b * 4] = 0;
            i[b * 4 + 1] = 0;
            i[b * 4 + 2] = 0;
            i[b * 4 + 3] = 1;
            pal_set(b + 16, (int)i + b * 4);
        }
        pal_apply();
    }
    if (!g) {
        g_clear_color = 16;
        screen_clear();
        g_clear_color = 0;
        screen_show();
    }
    if (!g) {
        cd_play(g_hwnd, 2);
    }
    leaf_logo_check_skip((int)&g);
    if (!g) {
        fade_out_white(15);
        leaf_logo_wait((int)&g, 100);
    }
    leaf_logo_check_skip((int)&g);
    if (!g) {
        for (b = 0; b < 16; b++) {
            i[b * 4] = -1;
            i[b * 4 + 1] = -1;
            i[b * 4 + 2] = -1;
            i[b * 4 + 3] = 1;
            pal_set(b + 16, (int)i + b * 4);
        }
    }
    if (!g) {
        for (b = 1; b <= 4; b++) {
            pal_set(b + 16, (int)e + b * 4);
        }
    }
    if (!g) {
        pal_apply();
    }
    if (!g) {
        fade_out_white(0);
    }
    if (!g) {
        pic_draw_all();
        screen_flip_rows();
        screen_show();
    }
    if (!g) {
        fade_in_white(8);
    }
    leaf_logo_check_skip((int)&g);
    if (!g) {
        for (b = 0; b < 80; b++) {
            if (b == 50) {
                d[0] = -48;
                d[1] = -48;
                d[2] = -48;
            }
            for (c = 5; c < 16; c++) {
                h = c + b - 20;
                if (h & 1) {
                    leaf_logo_color((int)e + c * 4, h / 2);
                    pal_set(c + 16, (int)e + c * 4);
                }
            }
            pal_apply();
            leaf_logo_wait((int)&g, 40);
            if (g) {
                break;
            }
        }
    }
    if (!g) {
        for (b = 0; b < 160; b += 5) {
            leaf_logo_check_skip((int)&g);
            if (g) {
                break;
            }
            if (b & 1) {
                screen_flip_rows();
            }
            for (c = 0; c < 5; c++) {
                h = b - c * 4;
                if (h >= 0) {
                    draw_line(0, h, 639, h, 0);
                    draw_line(0, 479 - h, 639, 479 - h, 0);
                }
            }
            if (b & 1) {
                screen_flip_rows();
                screen_show();
            }
        }
    }
    if (!g) {
        leaf_logo_wait((int)&g, 1000);
    }
    fade_out(5);
    screen_clear();
    screen_show();
    pic_free(0);
    cd_stop(g_hwnd);
}

// FUNCTION 0x418DAB
int leaf_logo_color(int a1, int a2)
{
    int p;

    if (a2 < 0) {
        *(char *)(a1 + 2) = -1;
        *(char *)(a1 + 1) = *(char *)(a1 + 2);
        *(char *)a1 = *(char *)(a1 + 1);
        return;
    }
    p = a2 / 5;
    if (p < 5) {
        *(char *)a1 = g_leaf_step[p * 3] + *(unsigned char *)a1;
        *(char *)(a1 + 1) = g_leaf_step_g[p * 3] + *(unsigned char *)(a1 + 1);
        *(char *)(a1 + 2) = g_leaf_step_b[p * 3] + *(unsigned char *)(a1 + 2);
    }
}

// FUNCTION 0x418E56
int leaf_logo_wait(int a1, int a2)
{
    int p;
    int a;
    int b;
    unsigned char c;

    if (*(int *)a1 == 1) {
        return;
    }
    input_reset(0);
    timer_start((int)&p);
    while (1) {
        input_get((int)&b, (int)&a, (int)&c);
        if (c & 16) {
            *(int *)a1 = 1;
            return;
        }
        if (c & 32) {
            *(int *)a1 = 1;
            return;
        }
        if (g_state == 9) {
            *(int *)a1 = 1;
            return;
        }
        if (timer_passed(p, a2) == 1) {
            return;
        }
    }
}

// FUNCTION 0x418F13
int leaf_logo_check_skip(int a1)
{
    int p;
    unsigned char a;
    unsigned char b;

    if (*(int *)a1 == 1) {
        return;
    }
    input_get((int)&a, (int)&p, (int)&b);
    if (b & 16 || a & 16) {
        *(int *)a1 = 1;
    }
    if (b & 32 || a & 32) {
        *(int *)a1 = 1;
    }
}
