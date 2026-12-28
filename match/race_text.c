#include <windows.h>

int layer_clear();
int layer_create();
int layer_free();
int screen_put_layer();
int str_printf();
int text_put();

extern int g_race_text_layer[];
extern int g_race_text_w[];
extern int g_race_text_h[];
extern int g_race_text_x[];
extern int g_race_text_y[];
extern int g_layer_show[];
extern int g_layer_x[];
extern int g_layer_y[];
extern int g_layer_data[];
extern int g_race_text_row[];
extern int g_odds[];
extern int g_odds_5[];
extern int g_bets[];
extern int g_bets_5[];
extern int g_money;

// FUNCTION 0x40DB80
int race_text_init(void)
{
    int p;
    int a;

    for (p = 0; p < 6; p++) {
        a = g_race_text_layer[p];
        layer_create(g_race_text_w[p], g_race_text_h[p], a);
        g_layer_x[a * 7] = g_race_text_x[p];
        g_layer_y[a * 7] = g_race_text_y[p];
        g_layer_show[a * 7] = 1;
    }
}

// FUNCTION 0x40DC26
int race_text_free(void)
{
    int p;

    for (p = 0; p < 6; p++) {
        layer_free(g_race_text_layer[p]);
    }
}

// FUNCTION 0x40DC65
int race_text_draw(void)
{
    int p;
    int a;

    for (p = 0; p < 6; p++) {
        a = g_race_text_layer[p];
        if (g_layer_show[a * 7] == 1 && g_layer_data[a * 7]) {
            screen_put_layer(g_layer_x[a * 7], g_layer_y[a * 7], 0, 0, g_layer_data[a * 7]);
        }
    }
}

// FUNCTION 0x40DD10
int race_text_odds(void)
{
    int p[3];
    int a;

    layer_clear(0);
    layer_clear(1);
    for (a = 0; a < 5; a++) {
        str_printf((int)p, "%2d", g_odds[a * 2]);
        text_put((int)p, 0, g_race_text_row[a], 68, 69, 16, 0);
    }
    for (a = 0; a < 5; a++) {
        str_printf((int)p, "%2d", g_odds_5[a * 2]);
        text_put((int)p, 0, g_race_text_row[a], 68, 69, 16, 1);
    }
}

// FUNCTION 0x40DDE8
int race_text_bets(void)
{
    int p[3];
    int a;

    layer_clear(2);
    layer_clear(3);
    for (a = 0; a < 5; a++) {
        str_printf((int)p, "%2d", g_bets[a * 2]);
        text_put((int)p, 0, g_race_text_row[a], 66, 67, 16, 2);
    }
    for (a = 0; a < 5; a++) {
        str_printf((int)p, "%2d", g_bets_5[a * 2]);
        text_put((int)p, 0, g_race_text_row[a], 66, 67, 16, 3);
    }
}

// FUNCTION 0x40DEC0
int race_text_money(void)
{
    int p[13];

    layer_clear(4);
    str_printf((int)p, "%d", g_money);
    text_put((int)p, 0, 0, 66, 67, 24, 4);
}
