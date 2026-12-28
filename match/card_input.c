#include <windows.h>

extern int pad0, pad1;     // moves the symbols that follow in the compiler's memory

int card_draw();
int card_face_blink();
int card_talk_poke();
int card_text_score();
int input_get();
int input_reset();
int rnd();
int timer_passed();
int timer_start();
int wave_play();

extern int g_card_left[];
extern int g_card_top[];
extern int g_card_right[];
extern int g_card_bottom[];
extern int g_card_pokes;
extern int g_client_w;
extern int g_client_h;
extern int g_redraw;
extern int g_mouse_y;
extern int g_mouse_x;
extern int g_card_open[];
extern int g_card_taken[];
extern int g_card_cursor_on;
extern int g_state;
extern int g_screen_w;
extern int g_screen_h;
extern int g_card_cursor;
extern int g_card_se_move;
extern int g_card_se_pick;
extern int g_card_se_hit;
extern int g_card_cpu_knew;
extern int g_card_pick1;
extern int g_card_pick2;
extern int g_card_no[];
extern int g_card_known[];
extern int g_card_memory[];

// FUNCTION 0x419150
int card_pick(void)
{
    int p;
    int b;
    int a;
    int c;
    int d;
    int e;
    int f;
    unsigned char g;
    int h;
    int i;
    int j;
    int l;
    int k;
    int m;
    unsigned char n;

    input_reset(0);
    k = g_card_cursor;
    l = k;
    g_card_cursor_on = 1;
    p = 1;
    c = 0;
    f = c;
    h = f;
    e = h;
    while (1) {
        if (g_state == 9) {
            break;
        }
        input_get((int)&j, (int)&g, (int)&n);
        m = g_screen_w * g_mouse_x / g_client_w;
        a = g_screen_h * g_mouse_y / g_client_h;
        if (m != i || a != b) {
            i = m;
            b = a;
            for (d = 0; d < 25; d++) {
                if (g_card_left[d] <= m && (g_card_right[d] >= m && (g_card_top[d] <= a && g_card_bottom[d] >= a))) {
                    l = d;
                    break;
                }
            }
            if (d == 25) {
                l = 10000;
            }
        }
        if (n & 32) {
            if (l == 24) {
                wave_play(g_card_se_hit, 0);
                g_card_pokes++;
                card_talk_poke();
            } else if (l <= 23 && (!g_card_taken[l * 5] && !g_card_open[l * 5])) {
                wave_play(g_card_se_pick, 0);
                g_card_cursor = l;
                break;
            }
        }
        if (n & 16) {
        }
        if (g & 1) {
            if (!e || timer_passed(300, e) == 1) {
                if (l == 24) {
                    l = 0;
                } else if (l <= 5) {
                    l += 18;
                } else {
                    l -= 6;
                }
                wave_play(g_card_se_move, 0);
                if (!e) {
                    timer_start((int)&e);
                }
            }
        } else {
            e = 0;
        }
        if (g & 4) {
            if (!h || timer_passed(300, h) == 1) {
                if (l == 24) {
                    l = 0;
                } else if (l >= 18) {
                    l -= 18;
                } else {
                    l += 6;
                }
                wave_play(g_card_se_move, 0);
                if (!h) {
                    timer_start((int)&h);
                }
            }
        } else {
            h = 0;
        }
        if (g & 8) {
            if (!f || timer_passed(300, f) == 1) {
                if (l == 24) {
                    l = 0;
                } else if (!l || (l == 6 || (l == 12 || l == 18))) {
                    l += 5;
                } else {
                    l--;
                }
                wave_play(g_card_se_move, 0);
                if (!f) {
                    timer_start((int)&f);
                }
            }
        } else {
            f = 0;
        }
        if (g & 2) {
            if (!c || timer_passed(300, c) == 1) {
                if (l == 24) {
                    l = 0;
                } else if (l == 5 || (l == 11 || (l == 17 || l == 23))) {
                    l -= 5;
                } else {
                    l++;
                }
                wave_play(g_card_se_move, 0);
                if (!c) {
                    timer_start((int)&c);
                }
            }
        } else {
            c = 0;
        }
        if (k != l) {
            p = 1;
        }
        if (g_redraw == 1) {
            p = 1;
            g_redraw = 0;
            card_text_score();
        }
        p |= card_face_blink();
        if (p == 1) {
            p = 0;
            g_card_cursor = l;
            k = l;
            card_draw();
        }
    }
    g_card_cursor_on = 0;
}

// FUNCTION 0x41961A
int card_pick_cpu(int a1)
{
    int p;
    int a;
    int b;
    int c[6];
    int d;
    int e[144];
    int f;
    int g;
    int h[24];

    for (f = 0; f < 6; f++) {
        for (g = 0; g < 4; g++) {
            *(int *)((char *)e + (f * 96 + g * 4)) = 0;
        }
    }
    for (f = 0; f < 6; f++) {
        c[f] = 0;
    }
    for (f = 0; f < 24; f++) {
        if (g_card_taken[f * 5] == 1 || g_card_open[f * 5] == 1) {
            h[f] = 0;
        } else {
            h[f] = 1;
        }
    }
    for (f = 0; f < 24; f++) {
        if (!g_card_taken[f * 5] && (!g_card_open[f * 5] && g_card_known[f * 5] == 1)) {
            h[f] = 2;
            d = g_card_memory[f * 5] % 6;
            b = c[d];
            *(int *)((char *)e + (d * 96 + b * 4)) = f;
            c[d]++;
        }
    }
    a = 0;
    for (f = 0; f < 6; f++) {
        if (c[f] >= 2) {
            a = 1;
            break;
        }
    }
    p = 2;
    for (f = 0; f < 24; f++) {
        if (h[f] == 1) {
            p = 1;
            break;
        }
    }
    switch (a1) {
    case 1:
        if (a == 1) {
            d = (unsigned)rnd(2) % 6;
            while (1) {
                if (c[d] >= 2) {
                    g_card_pick1 = *(int *)((char *)e + (d * 96 + (unsigned)rnd(2) % c[d] * 4));
                    break;
                }
                d++;
                if (d >= 6) {
                    d = 0;
                }
            }
        } else {
            d = (unsigned)rnd(2) % 24;
            while (1) {
                if (h[d] == p) {
                    g_card_pick1 = d;
                    break;
                }
                d++;
                if (d >= 24) {
                    d = 0;
                }
            }
        }
        return;
    case 2:
        d = g_card_no[g_card_pick1 * 5] % 6;
        if (c[d] >= 1) {
            g_card_cpu_knew = 1;
            g_card_pick2 = *(int *)((char *)e + (d * 96 + (unsigned)rnd(2) % c[d] * 4));
        } else {
            g_card_cpu_knew = 0;
            d = (unsigned)rnd(2) % 24;
            while (1) {
                if (h[d] == p) {
                    g_card_pick2 = d;
                    break;
                }
                d++;
                if (d >= 24) {
                    d = 0;
                }
            }
        }
        return;
    }
}
