#include <windows.h>

int spr_draw();

extern int g_card_x[];
extern int g_card_y[];
extern int g_card_spr;
extern int g_card_no[];
extern int g_card_open[];
extern int g_card_taken[];
extern int g_card_cip;
extern int g_card_cursor_cel[];
extern int g_card_cursor_x[];
extern int g_card_cursor_y[];
extern int g_card_cursor_on;
extern int g_mesh;
extern int g_card_stage;
extern int g_card_stage_on;
extern int g_card_result;

// FUNCTION 0x416DE0
int card_draw_cards(void)
{
    int a;
    int b;
    int c;
    int d;
    int p;

    for (b = 0; b < 24; b++) {
        if (!g_card_taken[b * 5]) {
            p = g_card_spr;
            if (!g_card_open[b * 5]) {
                d = 24;
            } else {
                d = g_card_no[b * 5];
            }
            if ((unsigned)*(int *)p > 25) {
                a = *(int *)(p + 104);
                c = (unsigned)a / 2 * 2 + g_card_spr;
                spr_draw(g_card_x[b] + 2, g_card_y[b] + 2, c, 0, 0, g_card_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
            }
            if ((unsigned)*(int *)p > d) {
                a = *(int *)(p + d * 4 + 4);
                c = (unsigned)a / 2 * 2 + g_card_spr;
                spr_draw(g_card_x[b], g_card_y[b], c, 0, 0, g_card_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
            }
        }
    }
}

// FUNCTION 0x416F38
int card_draw_panels(void)
{
    int p;
    int a;
    int b;

    p = g_card_spr;
    if ((unsigned)*(int *)p > 28) {
        a = *(int *)(p + 116);
        b = (unsigned)a / 2 * 2 + g_card_spr;
        spr_draw(336, 16, b, 0, 0, g_card_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
    if ((unsigned)*(int *)p > 29) {
        a = *(int *)(p + 120);
        b = (unsigned)a / 2 * 2 + g_card_spr;
        spr_draw(336, 64, b, 0, 0, g_card_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
}

// FUNCTION 0x417004
int card_draw_cursor(int a1, int a2)
{
    int p;
    int a;
    int b;

    if (!g_card_cursor_on) {
        return;
    }
    if (a2 > 24) {
        return;
    }
    if (a2 == 24) {
        a1 = 1;
    }
    p = g_card_spr;
    if ((unsigned)g_card_cursor_cel[a1] < *(int *)p) {
        a = *(int *)(p + g_card_cursor_cel[a1] * 4 + 4);
        b = (unsigned)a / 2 * 2 + g_card_spr;
        spr_draw(g_card_cursor_x[a2], g_card_cursor_y[a2], b, 0, 0, g_card_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
}

// FUNCTION 0x4170CA
int card_draw_stage(int a1)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;

    if (!g_card_stage_on) {
        return;
    }
    p = (g_card_stage + 1) / 10;
    a = (g_card_stage + 1) % 10;
    if (!p) {
        p = a;
        a = 100;
    }
    if (a1 >= 9) {
        a1 = 0;
    }
    d = a1 * 256 + (int)&g_mesh;
    b = g_card_spr;
    if ((unsigned)*(int *)b > 32) {
        c = *(int *)(b + 132);
        e = (unsigned)c / 2 * 2 + g_card_spr;
        spr_draw(320, 240, e, 0, 0, g_card_cip, 0, 0, 0, 0, 0, 0, 0, -1, 0, d);
    }
    if ((unsigned)(p + 33) < *(int *)b) {
        c = *(int *)(b + p * 4 + 136);
        e = (unsigned)c / 2 * 2 + g_card_spr;
        spr_draw(320, 240, e, 0, 0, g_card_cip, 0, 0, 0, 0, 0, 0, 0, -1, 0, d);
    }
    if (a != 100 && (unsigned)(a + 33) < *(int *)b) {
        c = *(int *)(b + a * 4 + 136);
        e = (unsigned)c / 2 * 2 + g_card_spr;
        spr_draw(352, 240, e, 0, 0, g_card_cip, 0, 0, 0, 0, 0, 0, 0, -1, 0, d);
    }
}

// FUNCTION 0x41728F
int card_draw_result(int a1)
{
    int a;
    int b;
    int c;
    int d;
    int p;

    if (!g_card_result) {
        return;
    }
    if (g_card_result == 1) {
        d = 30;
    } else {
        d = 31;
    }
    if (a1 >= 9) {
        a1 = 0;
    }
    b = a1 * 256 + (int)&g_mesh;
    p = g_card_spr;
    if ((unsigned)*(int *)p > d) {
        a = *(int *)(p + d * 4 + 4);
        c = (unsigned)a / 2 * 2 + g_card_spr;
        spr_draw(320, 240, c, 0, 0, g_card_cip, 0, 0, 0, 0, 0, 0, 0, -1, 0, b);
    }
}
