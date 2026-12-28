#include <windows.h>

int cd_play();
int cd_stop();
int input_get();
int input_reset();
int race_draw();
int race_text_bets();
int race_text_money();
int race_text_odds();
int timer_passed();
int timer_start();
int wave_play();

extern int g_bet_left[];
extern int g_bet_top[];
extern int g_bet_right[];
extern int g_bet_bottom[];
extern int g_hwnd;
extern int g_money;
extern int g_bet_cursor;
extern int g_client_w;
extern int g_client_h;
extern int g_redraw;
extern int g_mouse_y;
extern int g_mouse_x;
extern int g_race_se_move;
extern int g_race_se_coin;
extern int g_race_se_start;
extern int g_state;
extern int g_screen_w;
extern int g_screen_h;
extern int g_bet_cursor_on;
extern int g_bets[];

// FUNCTION 0x429D30
int race_bet(void)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    unsigned char f;
    int h;
    int j;
    int i;
    int k;
    int g;
    unsigned char l;

    cd_play(g_hwnd, 21);
    input_reset(0);
    g_bet_cursor = 0;
    i = g_bet_cursor;
    j = i;
    g_bet_cursor_on = 1;
    p = 1;
    b = 0;
    d = 0;
    while (1) {
        if (g_state == 9) {
            break;
        }
        input_get((int)&h, (int)&f, (int)&l);
        k = g_mouse_x;
        a = g_mouse_y;
        k = g_screen_w * k / g_client_w;
        a = g_screen_h * a / g_client_h;
        if (g != k || c != a) {
            g = k;
            c = a;
            for (e = 0; e < 11; e++) {
                if (g_bet_left[e] <= k && (g_bet_right[e] >= k && (g_bet_top[e] <= a && g_bet_bottom[e] >= a))) {
                    j = e;
                    break;
                }
            }
            if (e == 11) {
                j = 10000;
            }
        }
        if (f & 32) {
            if (!b || timer_passed(200, b) == 1) {
                if (g_bet_cursor == 10) {
                    wave_play(g_race_se_start, 0);
                    Sleep(1000);
                    break;
                } else if (g_bet_cursor <= 9 && ((unsigned)g_bets[g_bet_cursor * 2] < 20 && (unsigned)g_money > 0)) {
                    g_bets[g_bet_cursor * 2]++;
                    race_text_bets();
                    g_money--;
                    race_text_money();
                    wave_play(g_race_se_coin, 0);
                    p = 1;
                }
                if (!b) {
                    timer_start((int)&b);
                }
            }
        } else {
            b = 0;
        }
        if (f & 16) {
            if (!d || timer_passed(200, d) == 1) {
                if (g_bet_cursor <= 9) {
                    if ((unsigned)g_bets[g_bet_cursor * 2] > 0) {
                        g_bets[g_bet_cursor * 2]--;
                        race_text_bets();
                        g_money++;
                        race_text_money();
                        wave_play(g_race_se_coin, 0);
                        p = 1;
                    }
                } else if (g_bet_cursor == 10) {
                }
                if (!d) {
                    timer_start((int)&d);
                }
            }
        } else {
            d = 0;
        }
        if (l & 1) {
            if (j > 10) {
                j = 0;
            } else if (!j) {
                j = 9;
            } else if (j != 10) {
                j--;
            }
            wave_play(g_race_se_move, 0);
        }
        if (l & 4) {
            if (j > 10) {
                j = 0;
            } else if (j == 9) {
                j = 0;
            } else if (j != 10) {
                j++;
            }
            wave_play(g_race_se_move, 0);
        }
        if (l & 8) {
            if (j > 10) {
                j = 0;
            } else if (j >= 5 && j <= 9) {
                j -= 5;
            } else if (j >= 0 && j <= 4) {
                j = 10;
            }
            wave_play(g_race_se_move, 0);
        }
        if (l & 2) {
            if (j > 10) {
                j = 0;
            } else if (j >= 0 && j <= 4) {
                j += 5;
            } else if (j == 10) {
                j = 0;
            }
            wave_play(g_race_se_move, 0);
        }
        if (i != j) {
            p = 1;
        }
        if (g_redraw == 1) {
            p = 1;
            g_redraw = 0;
            race_text_money();
            race_text_bets();
            race_text_odds();
        }
        if (p == 1) {
            p = 0;
            g_bet_cursor = j;
            i = j;
            race_draw();
        }
    }
    g_bet_cursor_on = 0;
    cd_stop(g_hwnd);
}
