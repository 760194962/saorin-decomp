#include <windows.h>

extern int pad0, pad1, pad2;     // moves the symbols that follow in the compiler's memory

int cd_play();
int cd_stop();
int map_draw();
int race_bonus_review();
int race_draw_cursor();
int race_draw_result();
int race_draw_runners();
int race_draw_signs();
int race_text_bets();
int race_text_draw();
int race_text_money();
int race_text_odds();
int rnd();
int screen_clear();
int screen_flip_rows();
int screen_show();
int runner_dash(int a1);
int runner_get_up(int a1);
int runner_lie_down(int a1);
int runner_rest(int a1);
int runner_run(int a1);
int runner_stall(int a1);
int runner_tired(int a1);

extern int g_race_cip;
extern int g_race_back_cip;
extern int g_race_spr;
extern int g_race_review;
extern int g_race_back_map;
extern int g_hwnd;
extern int g_goal_count;
extern int g_redraw;
extern int g_state;
extern int g_runner_state[];
extern int g_runner_run_cel[];
extern int g_goal_order[];
extern int g_runner[];
extern int g_runner_tired_cel[];
extern int g_runner_lie_cel[];
extern int g_runner_rest_cel[];
extern int g_runner_up_cel[];

// FUNCTION 0x41E7E0
int race_draw(void)
{
    if (!g_race_back_map || (!g_race_back_cip || (!g_race_spr || !g_race_cip))) {
        return;
    }
    screen_clear();
    map_draw(0, 0, 0, 0, g_race_back_map, g_race_back_cip, 0);
    race_draw_runners();
    race_draw_signs();
    race_text_draw();
    race_draw_result();
    race_draw_cursor();
    screen_flip_rows();
    screen_show();
    if (g_race_review == 1) {
        g_race_review = 0;
        race_bonus_review();
        g_race_review = 0;
    }
}

// FUNCTION 0x41E890
int race_run(void)
{
    int p;

    cd_play(g_hwnd, 22);
    g_goal_count = 0;
    while (1) {
        rnd(1);
        if (g_state == 9) {
            break;
        }
        if (g_redraw == 1) {
            g_redraw = 0;
            race_text_money();
            race_text_bets();
            race_text_odds();
        }
        for (p = 0; p < 5; p++) {
            switch (g_runner_state[p * 14]) {
            case 1:
                break;
            case 0:
                runner_run(p);
                break;
            case 4:
                runner_tired(p);
                break;
            case 2:
                runner_lie_down(p);
                break;
            case 3:
                runner_rest(p);
                break;
            case 5:
                runner_get_up(p);
                break;
            case 6:
                runner_dash(p);
                break;
            case 7:
                runner_stall(p);
                break;
            }
        }
        race_draw();
        if ((unsigned)g_goal_count >= 2) {
            break;
        }
    }
    cd_stop(g_hwnd);
}

// FUNCTION 0x41EA10
int runner_run(int a1)
{
    int p;

    p = (int)g_runner + a1 * 56;
    *(int *)(p + 24) += *(int *)(p + 28);
    *(int *)(p + 8) = g_runner_run_cel[*(int *)(p + 16)];
    if ((unsigned)*(int *)(p + 36) > 0) {
        (*(int *)(p + 36))--;
    }
    if ((unsigned)*(int *)(p + 24) >= 10) {
        *(int *)(p + 24) -= 10;
        *(int *)p += 3;
        (*(int *)(p + 16))++;
        if ((unsigned)*(int *)(p + 16) >= 4) {
            *(int *)(p + 16) = 0;
            if (!*(int *)(p + 36)) {
                *(int *)(p + 24) = 0;
                *(int *)(p + 20) = 4;
                if ((unsigned)*(int *)(p + 28) > 6) {
                    (*(int *)(p + 28))--;
                }
            }
        }
        if ((unsigned)*(int *)p >= 592) {
            g_goal_order[g_goal_count] = a1;
            g_goal_count++;
            *(int *)(p + 20) = 1;
            *(int *)(p + 8) = 12;
        }
    }
}

// FUNCTION 0x41EB08
int runner_tired(int a1)
{
    int p;

    p = (int)g_runner + a1 * 56;
    *(int *)(p + 8) = g_runner_tired_cel[*(int *)(p + 16)];
    (*(int *)(p + 16))++;
    if ((unsigned)*(int *)(p + 16) >= 20) {
        *(int *)(p + 16) = 0;
        if ((unsigned)((unsigned)rnd(2) % 100) < *(int *)(p + 52)) {
            *(int *)(p + 36) = (unsigned)rnd(2) % 100 + (unsigned)rnd(2) % 80;
            *(int *)(p + 20) = 0;
            return;
        }
        if ((unsigned)((unsigned)rnd(2) % 100) < 5) {
            *(int *)(p + 20) = 7;
            return;
        }
        *(int *)(p + 20) = 2;
    }
}

// FUNCTION 0x41EBED
int runner_lie_down(int a1)
{
    int p;

    p = (int)g_runner + a1 * 56;
    *(int *)(p + 8) = g_runner_lie_cel[*(int *)(p + 16)];
    (*(int *)(p + 16))++;
    if ((unsigned)*(int *)(p + 16) >= 12) {
        *(int *)(p + 16) = 0;
        *(int *)(p + 20) = 3;
    }
}

// FUNCTION 0x41EC49
int runner_rest(int a1)
{
    int p;

    p = (int)g_runner + a1 * 56;
    *(int *)(p + 8) = g_runner_rest_cel[*(int *)(p + 16)];
    (*(int *)(p + 16))++;
    if ((unsigned)*(int *)(p + 16) >= 12) {
        *(int *)(p + 16) = 0;
        if ((unsigned)*(int *)(p + 24) > *(int *)(p + 44)) {
            *(unsigned *)(p + 24) += (unsigned)rnd(2) % 50 + *(int *)(p + 24) * 4;
            *(int *)(p + 20) = 5;
        } else {
            *(int *)(p + 36) += *(int *)(p + 40);
            if ((unsigned)*(int *)(p + 36) > *(int *)(p + 32)) {
                *(int *)(p + 36) = *(int *)(p + 32);
            }
            (*(int *)(p + 24))++;
        }
        return;
    }
    *(int *)(p + 36) += *(int *)(p + 40);
    if ((unsigned)*(int *)(p + 36) > *(int *)(p + 32)) {
        *(int *)(p + 36) = *(int *)(p + 32);
    }
    (*(int *)(p + 24))++;
}

// FUNCTION 0x41ED43
int runner_get_up(int a1)
{
    int p;
    int a;

    p = (int)g_runner + a1 * 56;
    *(int *)(p + 8) = g_runner_up_cel[*(int *)(p + 16)];
    (*(int *)(p + 16))++;
    if ((unsigned)*(int *)(p + 16) >= 5) {
        *(int *)(p + 16) = 0;
        a = 10 - *(int *)(p + 28);
        if ((unsigned)((unsigned)rnd(2) % 100) < a + 5) {
            *(int *)(p + 20) = 6;
            *(unsigned *)(p + 44) += (unsigned)rnd(2) % 300;
            return;
        }
        *(int *)(p + 20) = 0;
    }
}

// FUNCTION 0x41EDF6
int runner_dash(int a1)
{
    int p;

    p = (int)g_runner + a1 * 56;
    *(int *)(p + 8) = g_runner_run_cel[*(int *)(p + 16)];
    *(int *)p += 8;
    (*(int *)(p + 16))++;
    if ((unsigned)*(int *)(p + 36) > 1) {
        *(int *)(p + 36) -= 2;
    } else {
        *(int *)(p + 36) = 0;
    }
    if ((unsigned)*(int *)(p + 16) >= 4) {
        *(int *)(p + 16) = 0;
        if (!*(int *)(p + 36)) {
            *(int *)(p + 24) = 0;
            *(int *)(p + 20) = 4;
        }
    }
    if ((unsigned)*(int *)p >= 592) {
        g_goal_order[g_goal_count] = a1;
        g_goal_count++;
        *(int *)(p + 20) = 1;
        *(int *)(p + 8) = 12;
    }
}

// FUNCTION 0x41EECB
int runner_stall(int a1)
{
    int p;

    p = (int)g_runner + a1 * 56;
    *(int *)(p + 8) = 0;
    if (*(int *)(p + 24) == 250) {
        *(int *)(p + 20) = 0;
    }
    (*(int *)(p + 24))++;
}
