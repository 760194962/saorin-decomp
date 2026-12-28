#include <windows.h>

int spr_draw();

extern int g_race_cip;
extern int g_race_spr;
extern int g_runner[];
extern int g_bet_x[];
extern int g_bet_y[];
extern int g_bet_of_pair[];
extern int g_goal_order;
extern int g_goal_second;
extern int g_race_result_on;
extern int g_bet_cursor;
extern int g_bet_cursor_on;

// FUNCTION 0x427080
int race_draw_runners(void)
{
    int p;
    int a;
    int b;
    int c;
    int d;

    for (c = 0; c < 5; c++) {
        a = g_race_spr;
        d = g_race_spr;
        p = (int)g_runner + c * 56;
        if ((unsigned)*(int *)(p + 8) < *(int *)a) {
            b = *(int *)(c * 52 + *(int *)(p + 8) * 4 + a + 4);
            d += b & -2;
            spr_draw(*(int *)p, *(int *)(p + 4), d, 0, 0, g_race_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
        }
    }
}

// FUNCTION 0x427142
int race_draw_signs(void)
{
    int p;
    int a;
    int b;
    int c;
    int d;

    for (c = 0; c < 5; c++) {
        a = g_race_spr;
        d = g_race_spr;
        p = (int)g_runner + c * 56;
        if ((unsigned)*(int *)(p + 12) < *(int *)a) {
            b = *(int *)(a + *(int *)(p + 12) * 4 + 4);
            d += b & -2;
            spr_draw(70, *(int *)(p + 4), d, 0, 0, g_race_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
        }
    }
}

// FUNCTION 0x4271EF
int race_set_signs(int a1)
{
    int p;
    int a;

    for (a = 0; a < 5; a++) {
        p = (int)g_runner + a * 56;
        switch (a1) {
        case 0:
            *(int *)(p + 12) = a + 65;
            break;
        case 1:
        case 2:
            *(int *)(p + 12) = a1 + 69;
            break;
        default:
            *(int *)(p + 12) = 1000;
            break;
            break;
        }
    }
}

// FUNCTION 0x427293
int race_draw_result(void)
{
    int p;
    int a;
    int b;
    int c;

    if (!g_race_result_on) {
        return;
    }
    c = *(int *)((char *)g_bet_of_pair + (g_goal_order * 20 + g_goal_second * 4));
    p = g_race_spr;
    b = g_race_spr;
    if ((unsigned)*(int *)p > 72) {
        a = *(int *)(p + 292);
        b += a & -2;
        spr_draw(g_bet_x[c], g_bet_y[c], b, 0, 0, g_race_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
}

// FUNCTION 0x42733F
int race_draw_cursor(void)
{
    int p;
    int a;
    int b;

    if (!g_bet_cursor_on) {
        return;
    }
    if (g_bet_cursor > 11) {
        return;
    }
    if (g_bet_cursor < 11) {
        p = g_race_spr;
        b = g_race_spr;
        if ((unsigned)*(int *)p > 72) {
            a = *(int *)(p + 292);
            b += a & -2;
            spr_draw(g_bet_x[g_bet_cursor], g_bet_y[g_bet_cursor], b, 0, 0, g_race_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
        }
    }
}
