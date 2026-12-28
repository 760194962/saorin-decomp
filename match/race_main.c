#include <windows.h>

extern int pad0, pad1, pad2, pad3, pad4, pad5, pad6, pad7;     // moves the symbols that follow in the compiler's memory

int fade_in();
int fade_out();
int file_size();
int input_get();
int input_reset();
int pal_restore();
int pal_save();
int pic_draw_all();
int pic_free();
int pic_load();
int race_bet();
int race_data_free();
int race_data_init();
int race_data_load();
int race_draw();
int race_load_wave();
int race_money_load();
int race_money_save();
int race_run();
int race_set_signs();
int race_text_bets();
int race_text_free();
int race_text_init();
int race_text_money();
int race_text_odds();
int rnd();
int screen_clear();
int screen_flip_rows();
int screen_save_bmp();
int screen_show();
int str_printf();
int timer_passed();
int timer_start();
int wave_free();
int wave_play();
int race_bonus(int a1);
int race_countdown(void);
int race_goal(void);
int race_init_runners(void);
int race_make_odds(void);
int race_pay(void);

extern int g_race_review;
extern int g_state;
extern int g_bet_cursor_on;
extern int g_race_result_on;
extern int g_runner_y[];
extern int g_runner;
extern int g_odds_base[];
extern int g_odds_range[];
extern int g_runner0_power;
extern int g_runner3_power;
extern int g_runner2_power;
extern int g_runner1_power;
extern int g_runner4_power;
extern int g_odds[];
extern int g_bets[];
extern int g_race_se_count;
extern int g_race_se_go;
extern int g_race_bonus_seen[];
extern int g_bet_of_pair[];
extern int g_money;
extern int g_race_bonus_money[];
extern int g_race_se_coin;
extern int g_goal_order;
extern int g_goal_second;
extern int g_pic_opaque;
extern int g_pic_show;
extern int g_pic_x;
extern int g_pic_y;
extern int g_hwnd;

// FUNCTION 0x419CB0
int race_main(void)
{
    rnd(1);
    race_data_init();
    race_data_load();
    race_money_load();
    race_text_init();
    fade_out(0);
    g_race_result_on = 0;
    g_bet_cursor_on = 0;
    g_race_review = 0;
    while (1) {
        if (g_state == 9) {
            break;
        }
        race_init_runners();
        race_make_odds();
        race_text_odds();
        race_text_bets();
        race_text_money();
        if (g_state == 9) {
            break;
        }
        race_draw();
        fade_in(5);
        race_bet();
        if (g_state == 9) {
            break;
        }
        race_countdown();
        if (g_state == 9) {
            break;
        }
        race_run();
        if (g_state == 9) {
            break;
        }
        race_goal();
        if (g_state == 9) {
            break;
        }
        race_pay();
        if (g_state == 9) {
            break;
        }
        fade_out(5);
    }
    fade_out(5);
    screen_clear();
    screen_show();
    race_money_save();
    race_text_free();
    race_data_free();
}

// FUNCTION 0x419DF2
int race_init_runners(void)
{
    int p;
    int a;

    g_race_result_on = 0;
    p = (int)&g_runner;
    for (a = 0; a < 5; a++) {
        *(int *)p = 38;
        *(int *)(p + 4) = g_runner_y[a];
        *(int *)(p + 8) = 6;
        *(int *)(p + 12) = a + 65;
        *(int *)(p + 16) = 0;
        *(int *)(p + 20) = 0;
        *(int *)(p + 24) = (unsigned)rnd(2) % 400;
        *(int *)(p + 28) = (unsigned)rnd(2) % 6 + 5;
        *(int *)(p + 32) = (unsigned)rnd(2) % 100 + (unsigned)rnd(2) % 50 + (unsigned)rnd(2) % 30;
        *(int *)(p + 36) = (unsigned)rnd(2) % 100 + (unsigned)rnd(2) % 50 + (unsigned)rnd(2) % 30;
        *(int *)(p + 40) = (unsigned)rnd(2) % 5 + 1;
        *(int *)(p + 44) = (unsigned)rnd(2) % 100 + 10;
        *(int *)(p + 52) = (unsigned)rnd(2) % 70 + 10;
        if ((unsigned)*(int *)(p + 36) <= 50) {
            *(int *)(p + 36) = 0;
            *(int *)(p + 24) = 0;
        }
        if ((unsigned)*(int *)(p + 28) <= 6) {
            *(int *)(p + 52) += 20;
        }
        *(int *)(p + 48) = 0;
        *(int *)(p + 48) += *(int *)(p + 28) * 2;
        *(unsigned *)(p + 48) += (unsigned)*(int *)(p + 32) >> 2;
        p += 56;
    }
}

// FUNCTION 0x419FE5
int race_make_odds(void)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int g;
    int h;
    int i[1];
    int j;
    int k[10];
    int l;
    int m;

    i[0] = g_runner1_power + g_runner0_power;
    h = g_runner2_power + g_runner0_power;
    g = g_runner3_power + g_runner0_power;
    f = g_runner4_power + g_runner0_power;
    e = g_runner1_power + g_runner2_power;
    d = g_runner1_power + g_runner3_power;
    c = g_runner4_power + g_runner1_power;
    b = g_runner2_power + g_runner3_power;
    a = g_runner4_power + g_runner2_power;
    p = g_runner4_power + g_runner3_power;
    for (l = 0; l < 10; l++) {
        k[l] = l;
    }
    for (l = 0; l < 9; l++) {
        for (m = l + 1; m < 10; m++) {
            if ((unsigned)i[m] > i[l]) {
                j = i[l];
                i[l] = i[m];
                i[m] = j;
                j = k[l];
                k[l] = k[m];
                k[m] = j;
            }
        }
    }
    for (l = 0; l < 10; l++) {
        g_odds[k[l] * 2] = g_odds_base[l] + (unsigned)rnd(2) % g_odds_range[l];
        g_bets[l * 2] = 0;
    }
}

// FUNCTION 0x41A197
int race_countdown(void)
{
    wave_play(g_race_se_count, 0);
    Sleep(800);
    wave_play(g_race_se_count, 0);
    Sleep(800);
    wave_play(g_race_se_count, 0);
    Sleep(800);
    race_set_signs(1);
    race_draw();
    wave_play(g_race_se_go, 0);
    race_set_signs(2);
    race_draw();
    race_set_signs(3);
    race_draw();
}

// FUNCTION 0x41A230
int race_goal(void)
{
    wave_play(g_race_se_go, 0);
    Sleep(500);
    wave_play(g_race_se_go, 0);
}

// FUNCTION 0x41A266
int race_pay(void)
{
    int p;
    int a;
    int b[1];
    int c;
    int d;
    unsigned char e;
    int f;
    int g;
    int h;

    c = g_money;
    for (d = 0; d < 9; d++) {
        if (!g_race_result_on) {
            g_race_result_on = 1;
        } else {
            g_race_result_on = 0;
        }
        race_draw();
        Sleep(50);
    }
    g = *(int *)((char *)g_bet_of_pair + (g_goal_order * 20 + g_goal_second * 4));
    if (g_bets[g * 2]) {
        b[0] = race_load_wave(10, 1);
        wave_play(b[0], 0);
        input_reset(0);
        timer_start((int)&p);
        while (1) {
            input_get((int)&f, (int)&e, (int)&h);
            if (e & 32) {
                break;
            }
            if (e & 16) {
                break;
            }
            if (g_state == 9) {
                break;
            }
            if (timer_passed(p, 5000)) {
                break;
            }
        }
        a = g_bets[g * 2] * g_odds[g * 2] + g_money;
        if ((unsigned)a > 0xf423f) {
            a = 0xf423f;
        }
        input_reset(0);
        while (1) {
            input_get((int)&f, (int)&e, (int)&h);
            if (e & 32) {
                break;
            }
            if (e & 16) {
                break;
            }
            if (g_state == 9) {
                break;
            }
            if (a == g_money) {
                break;
            }
            g_money++;
            race_text_money();
            race_draw();
            wave_play(g_race_se_coin, 0);
        }
        g_money = a;
        for (d = 0; d < 10; d++) {
            g_bets[d * 2] = 0;
        }
        race_text_money();
        race_draw();
        Sleep(200);
        for (d = 0; d < 1; d++) {
            wave_free(b[d]);
        }
    }
    g_race_result_on = 0;
    race_draw();
    for (d = 0; d < 3; d++) {
        if (g_state == 9) {
            return;
        }
        if (!g_race_bonus_seen[d] && ((unsigned)g_race_bonus_money[d] > c && (unsigned)g_race_bonus_money[d] <= g_money)) {
            race_bonus(d);
            g_race_bonus_seen[d] = 1;
        }
    }
}

// FUNCTION 0x41A561
int race_bonus(int a1)
{
    int p[13];
    int a;
    int b;
    unsigned char c;

    pal_save();
    fade_out(10);
    screen_clear();
    screen_show();
    str_printf((int)p, "namcg%03d.grp", a1);
    pic_load("namahamu.pak", (int)p, 0);
    g_pic_show = 1;
    g_pic_opaque = 1;
    g_pic_x = 0;
    g_pic_y = 0;
    fade_out(0);
    pic_draw_all();
    screen_flip_rows();
    screen_show();
    fade_in(10);
    input_reset(0);
    while (1) {
        if (g_state == 9) {
            break;
        }
        input_get((int)&b, (int)&a, (int)&c);
        if (c & 32) {
            break;
        }
    }
    str_printf((int)p, "BONUSCG%d.bmp", a1 + 3);
    screen_save_bmp((int)p);
    pic_free(0);
    fade_out(10);
    screen_clear();
    screen_show();
    pal_restore();
    fade_out(0);
}

// 生ハムレース
// ボーナスＣＧはまだ見ることができません。
// 生ハムレース
// ボーナスＣＧはまだ見ることができません。
// FUNCTION 0x41A693
int race_bonus_review(void)
{
    int p[13];
    int a;
    int b;
    int c;
    unsigned char d;

    str_printf((int)p, "BONUSCG%d.bmp", 3);
    if (file_size((int)p) == -1) {
        return MessageBoxA(g_hwnd, "\x83{\x81[\x83i\x83X\x82" "b\x82" "f\x82\xcd\x82\xdc\x82\xbe\x8c\xa9\x82\xe9\x82\xb1\x82\xc6\x82\xaa\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\x81" "B", "\x90\xb6\x83n\x83\x80\x83\x8c\x81[\x83X", 0);
    }
    pal_save();
    for (a = 0; a < 3; a++) {
        str_printf((int)p, "BONUSCG%d.bmp", a + 3);
        if (file_size((int)p) == -1) {
            break;
        }
        fade_out(5);
        screen_clear();
        screen_show();
        if (g_state == 9) {
            break;
        }
        str_printf((int)p, "namcg%03d.grp", a);
        pic_load("namahamu.pak", (int)p, 0);
        g_pic_show = 1;
        g_pic_opaque = 1;
        g_pic_x = 0;
        g_pic_y = 0;
        fade_out(0);
        pic_draw_all();
        screen_flip_rows();
        screen_show();
        fade_in(5);
        input_reset(0);
        while (1) {
            if (g_state == 9) {
                break;
            }
            input_get((int)&c, (int)&b, (int)&d);
            if (d & 32) {
                break;
            }
        }
    }
    pic_free(0);
    fade_out(10);
    screen_clear();
    screen_show();
    pal_restore();
    fade_out(0);
    race_draw();
    fade_in(10);
    input_reset(0);
}
