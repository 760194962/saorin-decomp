#include <windows.h>

int card_bonus_review();
int card_draw_cards();
int card_draw_cursor();
int card_draw_panels();
int card_draw_result();
int card_draw_stage();
int card_draw_window();
int card_face_draw();
int card_face_set();
int card_pick();
int card_pick_cpu();
int card_talk_hit();
int card_talk_miss();
int card_talk_start();
int card_text_draw();
int card_text_score();
int cd_play();
int cd_stop();
int map_draw();
int rnd();
int screen_clear();
int screen_flip_rows();
int screen_show();
int wave_play();
int card_all_taken(void);
int card_judge(int a1);

extern int g_card_cursor_type;
extern int g_card_review;
extern int g_card_result_mesh;
extern int g_card_stage_mesh;
extern int g_card_spr;
extern int g_card_cip;
extern int g_card_back_cip;
extern int g_card_cursor;
extern int g_card_back_map;
extern int g_hwnd;
extern int g_card_pick1;
extern int g_card_pick2;
extern int g_card_open[];
extern int g_state;
extern int g_card_combo[];
extern int g_card_combo_cpu;
extern int g_card_se_open;
extern int g_card_cpu_first;
extern int g_card_remember_rate[];
extern int g_card_keep_rate[];
extern int g_card_sure_rate[];
extern int g_card_pokes;
extern int g_card_no[];
extern int g_card_taken[];
extern int g_card_known[];
extern int g_card_memory[];
extern int g_card_wins;
extern int g_card_points[];
extern int g_card_pairs[];

// FUNCTION 0x40DFF0
int card_draw(void)
{
    if (!g_card_back_map || (!g_card_back_cip || (!g_card_spr || !g_card_cip))) {
        return;
    }
    screen_clear();
    map_draw(0, 0, 0, 0, g_card_back_map, g_card_back_cip, 0);
    card_draw_cards();
    card_draw_panels();
    card_face_draw();
    card_draw_window();
    card_text_draw();
    card_draw_stage(g_card_stage_mesh);
    card_draw_result(g_card_result_mesh);
    card_draw_cursor(g_card_cursor_type, g_card_cursor);
    screen_flip_rows();
    screen_show();
    if (g_card_review == 1) {
        g_card_review = 0;
        card_bonus_review();
        g_card_review = 0;
    }
}

// FUNCTION 0x40E0D0
int card_play(void)
{
    int p;

    cd_play(g_hwnd, 19);
    p = 0;
    card_face_set(1, 0);
    card_talk_start();
    while (1) {
        rnd(1);
        if (g_state == 9) {
            break;
        }
        g_card_combo[0] = 0;
        g_card_combo_cpu = 0;
        while (1) {
            if (g_card_cpu_first == 1) {
                break;
            }
            card_pick();
            wave_play(g_card_se_open, 0);
            if (g_state == 9) {
                break;
            }
            g_card_pick1 = g_card_cursor;
            g_card_open[g_card_pick1 * 5] = 1;
            card_draw();
            card_pick();
            wave_play(g_card_se_open, 0);
            if (g_state == 9) {
                break;
            }
            g_card_pick2 = g_card_cursor;
            g_card_open[g_card_pick2 * 5] = 1;
            card_draw();
            Sleep(300);
            if (!card_judge(0)) {
                break;
            }
            g_card_open[g_card_pick1 * 5] = 0;
            g_card_open[g_card_pick2 * 5] = 0;
            card_draw();
            if (g_state == 9) {
                break;
            }
            if (card_all_taken()) {
                p = 1;
                break;
            }
        }
        Sleep(600);
        if (p == 1) {
            break;
        }
        if (g_state == 9) {
            break;
        }
        g_card_open[g_card_pick1 * 5] = 0;
        g_card_open[g_card_pick2 * 5] = 0;
        card_draw();
        if (g_state == 9) {
            break;
        }
        while (1) {
            g_card_cpu_first = 0;
            card_pick_cpu(1);
            wave_play(g_card_se_open, 0);
            if (g_state == 9) {
                break;
            }
            g_card_open[g_card_pick1 * 5] = 1;
            card_draw();
            Sleep(300);
            card_pick_cpu(2);
            wave_play(g_card_se_open, 0);
            if (g_state == 9) {
                break;
            }
            g_card_open[g_card_pick2 * 5] = 1;
            card_draw();
            Sleep(300);
            if (!card_judge(1)) {
                break;
            }
            g_card_open[g_card_pick1 * 5] = 0;
            g_card_open[g_card_pick2 * 5] = 0;
            card_draw();
            if (g_state == 9) {
                break;
            }
            if (card_all_taken()) {
                p = 1;
                break;
            }
        }
        if (p == 1) {
            Sleep(500);
            break;
        }
        Sleep(200);
        card_face_set(2, 0);
        card_draw();
        card_face_set(1, 0);
        Sleep(400);
        if (g_state == 9) {
            break;
        }
        g_card_open[g_card_pick1 * 5] = 0;
        g_card_open[g_card_pick2 * 5] = 0;
        card_draw();
    }
    cd_stop(g_hwnd);
    Sleep(1000);
}

// FUNCTION 0x40E482
int card_judge(int a1)
{
    int p;
    int a;
    int b;

    if (!g_card_pokes) {
        p = g_card_wins;
    } else if (g_card_pokes <= 6) {
        p = g_card_pokes;
    } else {
        p = 6;
    }
    if (g_card_no[g_card_pick2 * 5] % 6 == g_card_no[g_card_pick1 * 5] % 6) {
        g_card_taken[g_card_pick1 * 5] = 1;
        g_card_taken[g_card_pick2 * 5] = 1;
        g_card_pairs[a1] += 2;
        g_card_points[a1] += g_card_no[g_card_pick1 * 5] % 6 + 1;
        card_text_score();
        a = 1;
        g_card_combo[a1]++;
        card_talk_hit(a1);
    } else {
        card_talk_miss(a1);
        a = 0;
        if ((unsigned)((unsigned)rnd(2) % 100) <= g_card_remember_rate[p]) {
            g_card_known[g_card_pick1 * 5] = 1;
            g_card_memory[g_card_pick1 * 5] = g_card_no[g_card_pick1 * 5];
        } else {
            g_card_known[g_card_pick1 * 5] = 0;
        }
        if ((unsigned)((unsigned)rnd(2) % 100) <= g_card_remember_rate[p]) {
            g_card_known[g_card_pick2 * 5] = 1;
            g_card_memory[g_card_pick2 * 5] = g_card_no[g_card_pick2 * 5];
        } else {
            g_card_known[g_card_pick1 * 5] = 0;
        }
    }
    for (b = 0; b < 24; b++) {
        if ((unsigned)((unsigned)rnd(2) % 100) >= g_card_keep_rate[p]) {
            g_card_known[b * 5] = 0;
        }
    }
    for (b = 0; b < 24; b++) {
        if ((unsigned)((unsigned)rnd(2) % 100) >= g_card_sure_rate[p]) {
            g_card_memory[b * 5] = (unsigned)rnd(2) % 24;
        }
    }
    return a;
}

// FUNCTION 0x40E727
int card_all_taken(void)
{
    int p;

    for (p = 0; p < 24; p++) {
        if (!g_card_taken[p * 5]) {
            return 0;
        }
    }
    return 1;
}
