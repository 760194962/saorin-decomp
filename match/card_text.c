#include <windows.h>

int card_draw();
int card_face_blink();
int card_face_set();
int input_get();
int input_reset();
int layer_clear();
int layer_create();
int layer_free();
int rnd();
int screen_put_layer();
int spr_draw();
int str_printf();
int text_put();
int text_step();
int timer_passed();
int wave_play();

extern int g_card_layer[];
extern int g_card_layer_w[];
extern int g_card_layer_h[];
extern int g_card_layer_x[];
extern int g_card_layer_y[];
extern int g_layer_show[];
extern int g_layer_x[];
extern int g_layer_y[];
extern int g_layer1_show;
extern int g_layer_data[];
extern int g_card_score_y[];
extern int g_card_point_rule;
extern int g_card_points[];
extern int g_card_pairs[];
extern int g_card_talk_now;
extern int g_card_talk_pos;
extern int g_text_time;
extern int g_text_key_wait;
extern int g_text_delay;
extern int g_card_spr;
extern int g_card_cip;
extern int g_card_talk_text[];
extern int g_text_skip;
extern int g_redraw;
extern int g_state;
extern int g_text_end;
extern int g_card_stage;
extern int g_card_result;
extern int g_card_points_cpu;
extern int g_card_pairs_cpu;
extern int g_card_combo;
extern int g_card_combo_cpu;
extern int g_card_cpu_knew;
extern int g_card_poke_text[];
extern int g_card_pokes;
extern int g_client_w;
extern int g_client_h;
extern int g_mouse_y;
extern int g_mouse_x;
extern int g_screen_w;
extern int g_screen_h;
extern int g_card_cursor;
extern int g_card_se_hit;

// FUNCTION 0x4223A0
int card_text_init(void)
{
    int p;
    int a;

    for (p = 0; p < 2; p++) {
        a = g_card_layer[p];
        layer_create(g_card_layer_w[p], g_card_layer_h[p], a);
        g_layer_x[a * 7] = g_card_layer_x[p];
        g_layer_y[a * 7] = g_card_layer_y[p];
        g_layer_show[a * 7] = 1;
    }
    g_layer1_show = 0;
}

// FUNCTION 0x422450
int card_text_free(void)
{
    int p;

    for (p = 0; p < 2; p++) {
        layer_free(g_card_layer[p]);
    }
}

// FUNCTION 0x42248F
int card_text_draw(void)
{
    int p;
    int a;

    for (p = 0; p < 2; p++) {
        a = g_card_layer[p];
        if (g_layer_show[a * 7] == 1 && g_layer_data[a * 7]) {
            screen_put_layer(g_layer_x[a * 7], g_layer_y[a * 7], 0, 0, g_layer_data[a * 7]);
        }
    }
}

// %!2dまい
// %!2dまい
// %!3dポイント
// %!3dポイント
// FUNCTION 0x42253A
int card_text_score(void)
{
    int p[4];
    int a;

    layer_clear(0);
    if (!g_card_point_rule) {
        for (a = 0; a < 2; a++) {
            str_printf((int)p, "%!2d\x82\xdc\x82\xa2", g_card_pairs[a]);
            text_put((int)p, 0, g_card_score_y[a], 71, 73, 24, 0);
        }
        return;
    }
    for (a = 0; a < 2; a++) {
        str_printf((int)p, "%!3d\x83|\x83" "C\x83\x93\x83g", g_card_points[a]);
        text_put((int)p, 0, g_card_score_y[a], 71, 73, 24, 0);
    }
}

// FUNCTION 0x42261A
int card_talk_step(void)
{
    int p;

    p = 0;
    if (!g_layer1_show) {
        return p;
    }
    if (!g_text_key_wait && timer_passed(g_text_delay, g_text_time) == 1) {
        p = 1;
        g_card_talk_pos += text_step(g_card_talk_now, 0, 0, g_card_talk_pos, 1);
    }
    return p;
}

// FUNCTION 0x42269D
int card_draw_window(void)
{
    int p;
    int a;
    int b;

    if (!g_layer1_show) {
        return;
    }
    p = g_card_spr;
    if ((unsigned)*(int *)p > 43) {
        a = *(int *)(p + 176);
        b = (unsigned)a / 2 * 2 + g_card_spr;
        spr_draw(192, 304, b, 0, 0, g_card_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
}

// FUNCTION 0x422726
int card_talk(int a1)
{
    int p;
    int a;
    int b;
    unsigned char c;

    input_reset(0);
    g_text_key_wait = 0;
    layer_clear(1);
    g_layer1_show = 1;
    g_card_talk_pos = 0;
    switch (a1) {
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 52:
    case 53:
    case 54:
        card_face_set(2, 1);
        g_card_talk_now = g_card_talk_text[a1];
        break;
    default:
        card_face_set(1, 1);
        g_card_talk_now = g_card_talk_text[a1];
        break;
        break;
    }
    while (1) {
        input_get((int)&b, (int)&a, (int)&c);
        p = 0;
        p |= card_talk_step();
        p |= card_face_blink();
        if (g_text_key_wait == 1) {
            card_face_set(0, 0);
        } else {
            card_face_set(0, 1);
        }
        if (g_redraw == 1) {
            p = 1;
            g_redraw = 0;
        }
        if (p == 1) {
            card_draw();
        }
        if (c & 32) {
            if (!g_text_key_wait) {
                g_text_skip = 1;
            }
            g_text_key_wait = 0;
        }
        if (g_text_end == 1) {
            break;
        }
        if (g_state == 9) {
            break;
        }
    }
    g_layer1_show = 0;
    card_face_set(1, 0);
    card_draw();
}

// FUNCTION 0x4228EF
int card_talk_start(void)
{
    switch (g_card_stage) {
    case 0:
        return card_talk(20);
    case 1:
        return card_talk(21);
    case 2:
        return card_talk(22);
    case 3:
        return card_talk(23);
    case 4:
        return card_talk(24);
    case 5:
        return card_talk(25);
    case 6:
        return card_talk(26);
    }
}

// FUNCTION 0x4229A8
int card_talk_result(void)
{
    int p;

    switch (g_card_result) {
    case 1:
        if (!g_card_point_rule && g_card_pairs[0] >= 20 || g_card_point_rule == 1 && g_card_points[0] >= 34) {
            card_talk(11);
        } else {
            switch (g_card_stage) {
            case 0:
                card_talk(30);
                break;
            case 1:
                card_talk(31);
                break;
            case 2:
                card_talk(32);
                break;
            case 3:
                card_talk(33);
                break;
            case 4:
                card_talk(34);
                break;
            case 5:
                card_talk(35);
                break;
            case 6:
                card_talk(36);
                break;
            }
        }
        return;
    case 2:
        if (!g_card_point_rule && g_card_pairs[0] == g_card_pairs_cpu || g_card_point_rule == 1 && g_card_points[1] == g_card_points[0]) {
            if ((unsigned)((unsigned)rnd(2) % 100) < 50) {
                card_talk(15);
            } else {
                card_talk(16);
            }
        } else if (!g_card_point_rule && g_card_pairs_cpu >= 20 || g_card_point_rule == 1 && g_card_points_cpu >= 34) {
            card_talk(10);
        } else {
            p = (unsigned)rnd(2) % 30;
            if (p >= 0 && p <= 9) {
                card_talk(12);
            } else if (p >= 10 && p <= 19) {
                card_talk(13);
            } else if (p >= 20 && p <= 29) {
                card_talk(14);
            }
        }
        return;
    }
}

// FUNCTION 0x422C0C
int card_talk_hit(int a1)
{
    int p;

    p = (unsigned)rnd(2) % 40;
    switch (a1) {
    case 0:
        if (g_card_combo == 2) {
            if (p >= 0 && p <= 9) {
                card_talk(40);
            } else if (p >= 10 && p <= 19) {
                card_talk(41);
            } else if (p >= 20 && p <= 29) {
                card_talk(42);
            } else if (p >= 30 && p <= 39) {
            }
        }
        if (g_card_combo == 3) {
            if (p >= 0 && p <= 9) {
                card_talk(46);
            } else if (p >= 10 && p <= 19) {
                card_talk(47);
            } else if (p >= 20 && p <= 29) {
                card_talk(48);
            } else if (p >= 30 && p <= 39) {
            }
        }
        return;
    case 1:
        if (g_card_combo_cpu == 2) {
            if (p >= 0 && p <= 9) {
                card_talk(43);
            } else if (p >= 10 && p <= 19) {
                card_talk(44);
            } else if (p >= 20 && p <= 29) {
                card_talk(45);
            } else if (p >= 30 && p <= 39) {
            }
        }
        if (g_card_combo_cpu == 3) {
            if (p >= 0 && p <= 9) {
                card_talk(49);
            } else if (p >= 10 && p <= 19) {
                card_talk(50);
            } else if (p >= 20 && p <= 29) {
                card_talk(51);
            } else if (p >= 30 && p <= 39) {
            }
        }
        return;
    }
}

// FUNCTION 0x422E8B
int card_talk_miss(int a1)
{
    int p;

    p = (unsigned)rnd(2) % 100;
    switch (a1) {
    case 0:
        return;
    case 1:
        if (g_card_cpu_knew == 1) {
            if (p >= 0 && p <= 9) {
                card_talk(52);
            } else if (p >= 10 && p <= 19) {
                card_talk(53);
            } else if (p >= 20 && p <= 29) {
                card_talk(54);
            } else if (p >= 30 && p <= 100) {
            }
        }
        return;
    }
}

// FUNCTION 0x422F6C
int card_talk_poke(void)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    unsigned char g;

    c = 0;
    input_reset(0);
    g_text_key_wait = 0;
    layer_clear(1);
    g_layer1_show = 1;
    g_card_talk_pos = 0;
    card_face_set(3, 1);
    b = 3;
    g_card_talk_now = g_card_poke_text[(unsigned)rnd(2) % 21];
    p = 1;
    while (1) {
        input_get((int)&e, (int)&d, (int)&g);
        f = g_screen_w * g_mouse_x / g_client_w;
        a = g_screen_h * g_mouse_y / g_client_h;
        p |= card_talk_step();
        p |= card_face_blink();
        if (g_text_key_wait == 1) {
            card_face_set(0, 0);
        } else {
            card_face_set(0, 1);
        }
        if (g_redraw == 1) {
            p = 1;
            g_redraw = 0;
        }
        if (p == 1) {
            card_draw();
            p = 0;
        }
        if (g_text_key_wait == 1 && b != 1) {
            card_face_set(1, 0);
            b = 1;
            g_card_cursor = 10000;
            p = 1;
        }
        if (b != 3 && (f >= 490 && (f <= 590 && (a >= 130 && a <= 230)))) {
            card_face_set(2, 0);
            b = 2;
            g_card_cursor = 24;
            p = 1;
        }
        if (g & 32) {
            if (!g_text_key_wait) {
                g_text_skip = 1;
            }
            g_text_key_wait = 0;
            if (f >= 490 && (f <= 590 && (a >= 130 && a <= 230))) {
                c = 1;
                g_card_pokes++;
            }
        }
        if (g_text_end == 1) {
            if (c == 1) {
                c = 0;
                layer_clear(1);
                g_card_talk_pos = 0;
                g_card_talk_now = g_card_poke_text[(unsigned)rnd(2) % 21];
                card_face_set(3, 1);
                b = 3;
                wave_play(g_card_se_hit, 0);
            } else {
                break;
            }
        }
        if (g_state == 9) {
            break;
        }
    }
    g_layer1_show = 0;
    card_face_set(1, 0);
    card_draw();
    input_reset(0);
}
