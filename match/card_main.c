#include <windows.h>

extern int pad0, pad1, pad2, pad3, pad4, pad5, pad6;     // moves the symbols that follow in the compiler's memory

int card_data_free();
int card_data_init();
int card_data_load();
int card_draw();
int card_face_blink();
int card_load_wave();
int card_play();
int card_talk();
int card_talk_result();
int card_text_free();
int card_text_init();
int card_text_score();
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
int rnd();
int screen_clear();
int screen_flip_rows();
int screen_save_bmp();
int screen_show();
int str_printf();
int text_put_screen();
int wave_free();
int wave_play();
int card_bonus(int a1);
int card_show_result(void);
int card_show_stage(void);
int card_shuffle(void);

extern int g_card_bonus1_seen;
extern int g_card_bonus2_seen;
extern int g_card_first;
extern int g_card_cursor_type;
extern int g_card_review;
extern int g_card_pokes;
extern int g_card_point_rule;
extern int g_card_stage;
extern int g_card_result;
extern int g_card_stage_on;
extern int g_card_cursor_on;
extern int g_state;
extern int g_card_wins;
extern int g_card_cursor;
extern int g_card_cpu_first;
extern int g_card_no[];
extern int g_card_open[];
extern int g_card_taken[];
extern int g_card_known[];
extern int g_card_memory[];
extern int g_card_points;
extern int g_card_points_cpu;
extern int g_card_pairs;
extern int g_card_pairs_cpu;
extern int g_card_stage_mesh;
extern int g_card_result_mesh;
extern int g_pic_opaque;
extern int g_pic_show;
extern int g_pic_x;
extern int g_pic_y;
extern int g_hwnd;

// FUNCTION 0x407560
int card_main(void)
{
    rnd(1);
    card_data_init();
    card_data_load();
    card_text_init();
    fade_out(0);
    g_card_cursor_on = 0;
    g_card_stage_on = 0;
    g_card_result = 0;
    g_card_point_rule = 0;
    g_card_cursor = 0;
    g_card_cursor_type = 0;
    g_card_stage = 0;
    g_card_wins = 0;
    g_card_cpu_first = 0;
    g_card_review = 0;
    g_card_pokes = 0;
    g_card_first = 1;
    while (1) {
        if (g_state == 9) {
            break;
        }
        card_shuffle();
        card_text_score();
        if (g_state == 9) {
            break;
        }
        card_draw();
        fade_in(5);
        if (g_state == 9) {
            break;
        }
        if (g_card_first == 1) {
            card_talk(0);
            g_card_first = 0;
        }
        if (g_state == 9) {
            break;
        }
        card_show_stage();
        if (g_state == 9) {
            break;
        }
        card_play();
        if (g_state == 9) {
            break;
        }
        card_show_result();
        if (g_state == 9) {
            break;
        }
        fade_out(5);
        screen_clear();
        screen_show();
        if (g_card_wins >= 3) {
            if (!g_card_bonus1_seen) {
                card_bonus(0);
                g_card_bonus1_seen = 1;
            }
        }
        if (g_card_wins >= 7) {
            g_card_stage = 6;
            g_card_wins = 6;
            if (!g_card_bonus2_seen) {
                card_bonus(1);
                g_card_bonus2_seen = 1;
            }
        }
    }
    fade_out(5);
    screen_clear();
    screen_show();
    card_text_free();
    card_data_free();
}

// FUNCTION 0x407774
int card_shuffle(void)
{
    int p;
    int a[24];
    int b;

    for (b = 0; b < 24; b++) {
        a[b] = 0;
    }
    for (b = 0; b < 24; b++) {
        p = (unsigned)rnd(2) % 24;
        if (a[p] == 1) {
            while (1) {
                p++;
                if (p >= 24) {
                    p = 0;
                }
                if (!a[p]) {
                    break;
                }
            }
        }
        a[p] = 1;
        g_card_no[b * 5] = p;
        g_card_open[b * 5] = 0;
        g_card_taken[b * 5] = 0;
        g_card_known[b * 5] = 0;
        g_card_memory[b * 5] = 0;
    }
    g_card_pairs = 0;
    g_card_pairs_cpu = 0;
    g_card_points = 0;
    g_card_points_cpu = 0;
}

// FUNCTION 0x4078A0
int card_show_stage(void)
{
    int p;

    g_card_stage_on = 1;
    g_card_stage_mesh = 8;
    for (p = 0; p < 9; p += 2) {
        card_draw();
        g_card_stage_mesh -= 2;
    }
    Sleep(1000);
    for (p = 0; p < 9; p += 2) {
        g_card_stage_mesh += 2;
        card_draw();
    }
    g_card_stage_on = 0;
}

// FUNCTION 0x40792D
int card_show_result(void)
{
    int p;
    int a[1];
    int b;
    int c;
    int d;
    unsigned char e;

    if (!g_card_point_rule) {
        if (g_card_pairs > g_card_pairs_cpu) {
            g_card_result = 1;
            g_card_cpu_first = 0;
            a[0] = card_load_wave(2, 0);
        } else {
            g_card_result = 2;
            g_card_cpu_first = 1;
            a[0] = card_load_wave(3, 0);
        }
    } else if (g_card_points_cpu < g_card_points) {
        g_card_result = 1;
        g_card_cpu_first = 0;
        a[0] = card_load_wave(2, 0);
    } else {
        g_card_result = 2;
        g_card_cpu_first = 1;
        a[0] = card_load_wave(3, 0);
    }
    g_card_result_mesh = 8;
    wave_play(a[0], 0);
    for (b = 0; b < 9; b += 2) {
        card_draw();
        g_card_result_mesh -= 2;
    }
    g_card_result_mesh += 2;
    input_reset(0);
    p = 0;
    while (1) {
        if (g_state == 9) {
            break;
        }
        input_get((int)&d, (int)&c, (int)&e);
        p |= card_face_blink();
        if (p == 1) {
            p = 0;
            card_draw();
        }
        if (e & 32) {
            break;
        }
    }
    g_card_result_mesh -= 2;
    for (b = 0; b < 9; b += 2) {
        g_card_result_mesh += 2;
        card_draw();
    }
    card_talk_result();
    if (g_card_result == 1) {
        g_card_stage++;
        g_card_wins++;
    }
    g_card_result = 0;
    for (b = 0; b < 1; b++) {
        wave_free(a[b]);
    }
}

// うっうっうっ・・・、ひっく、ひっく
// うっうっうっ・・・、ひっく、ひっく
// うっうっうっ・・・、ひっく、ひっく
// %d回も叩くなんてひどいよう。
// FUNCTION 0x407B43
int card_bonus(int a1)
{
    int p[13];
    int a[13];
    int b;
    int c;
    unsigned char d;

    pal_save();
    fade_out(10);
    screen_clear();
    screen_show();
    str_printf((int)p, "brkcg%03d.grp", a1);
    pic_load("breakdwn.pak", (int)p, 0);
    g_pic_show = 1;
    g_pic_opaque = 1;
    g_pic_x = 0;
    g_pic_y = 0;
    fade_out(0);
    pic_draw_all();
    if (a1 == 1) {
        if (g_card_pokes > 0) {
            if (g_card_pokes >= 100) {
                text_put_screen("\x82\xa4\x82\xc1\x82\xa4\x82\xc1\x82\xa4\x82\xc1\x81" "E\x81" "E\x81" "E\x81" "A\x82\xd0\x82\xc1\x82\xad\x81" "A\x82\xd0\x82\xc1\x82\xad", 20, 30, 71, 73, 32);
            } else {
                str_printf((int)a, "%d\x89\xf1\x82\xe0\x92@\x82\xad\x82\xc8\x82\xf1\x82\xc4\x82\xd0\x82\xc7\x82\xa2\x82\xe6\x82\xa4\x81" "B", g_card_pokes);
                text_put_screen((int)a, 20, 30, 71, 73, 32);
            }
        }
    }
    screen_flip_rows();
    screen_show();
    fade_in(10);
    input_reset(0);
    while (1) {
        input_get((int)&c, (int)&b, (int)&d);
        if (d & 32) {
            break;
        }
    }
    if (a1 == 1 && g_card_pokes > 0) {
        screen_save_bmp("BONUSCGX.bmp");
    } else {
        str_printf((int)p, "BONUSCG%d.bmp", a1 + 1);
        screen_save_bmp((int)p);
    }
    pic_free(0);
    fade_out(10);
    screen_clear();
    screen_show();
    pal_restore();
    fade_out(0);
}

// 初音ちゃん
// ボーナスＣＧはまだ見ることができません。
// 初音ちゃん
// ボーナスＣＧはまだ見ることができません。
// うっうっうっ・・・、ひっく、ひっく
// うっうっうっ・・・、ひっく、ひっく
// うっうっうっ・・・、ひっく、ひっく
// %d回も叩くなんてひどいよう。
// %d回も叩くなんてひどいよう。
// もう叩いたりしないでね。
// FUNCTION 0x407CF7
int card_bonus_review(void)
{
    int p[13];
    int a[13];
    int b;
    int c;
    int d;
    int e;
    unsigned char f;

    str_printf((int)p, "BONUSCG%d.bmp", 1);
    if (file_size((int)p) == -1) {
        return MessageBoxA(g_hwnd, "\x83{\x81[\x83i\x83X\x82" "b\x82" "f\x82\xcd\x82\xdc\x82\xbe\x8c\xa9\x82\xe9\x82\xb1\x82\xc6\x82\xaa\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\x81" "B", "\x8f\x89\x89\xb9\x82\xbf\x82\xe1\x82\xf1", 0);
    }
    pal_save();
    b = 0;
    for (c = 0; c < 2; c++) {
        str_printf((int)p, "BONUSCG%d.bmp", c + 1);
        if (file_size((int)p) == -1) {
            if (c == 1) {
                if (file_size("BONUSCGX.bmp") == -1) {
                    break;
                }
                b = 1;
            } else {
                break;
            }
        }
        if (c == 1 && g_card_pokes > 0) {
            b = 1;
        }
        fade_out(5);
        screen_clear();
        screen_show();
        if (g_state == 9) {
            break;
        }
        str_printf((int)p, "brkcg%03d.grp", c);
        pic_load("breakdwn.pak", (int)p, 0);
        g_pic_show = 1;
        g_pic_opaque = 1;
        g_pic_x = 0;
        g_pic_y = 0;
        fade_out(0);
        pic_draw_all();
        if (c == 1) {
            if (b == 1) {
                if (g_card_pokes >= 100) {
                    text_put_screen("\x82\xa4\x82\xc1\x82\xa4\x82\xc1\x82\xa4\x82\xc1\x81" "E\x81" "E\x81" "E\x81" "A\x82\xd0\x82\xc1\x82\xad\x81" "A\x82\xd0\x82\xc1\x82\xad", 20, 30, 71, 73, 32);
                } else if (g_card_pokes > 0) {
                    str_printf((int)a, "%d\x89\xf1\x82\xe0\x92@\x82\xad\x82\xc8\x82\xf1\x82\xc4\x82\xd0\x82\xc7\x82\xa2\x82\xe6\x82\xa4\x81" "B", g_card_pokes);
                    text_put_screen((int)a, 20, 30, 71, 73, 32);
                } else {
                    text_put_screen("\x82\xe0\x82\xa4\x92@\x82\xa2\x82\xbd\x82\xe8\x82\xb5\x82\xc8\x82\xa2\x82\xc5\x82\xcb\x81" "B", 20, 30, 71, 73, 32);
                }
            }
        }
        screen_flip_rows();
        screen_show();
        fade_in(5);
        input_reset(0);
        while (1) {
            input_get((int)&e, (int)&d, (int)&f);
            if (f & 32) {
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
    card_draw();
    fade_in(10);
    input_reset(0);
}
