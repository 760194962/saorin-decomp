#include <windows.h>

int face_blink();
int face_set();
int input_get();
int input_reset();
int layer_clear();
int layer_create();
int layer_free();
int menu_draw();
int screen_put_layer();
int str_printf();
int text_put();
int text_step();
int time_get();
int timer_passed();

extern int g_menu_layer[];
extern int g_menu_layer_w[];
extern int g_menu_layer_h[];
extern int g_menu_layer_x[];
extern int g_menu_layer_y[];
extern int g_window_big;
extern int g_layer_show[];
extern int g_layer_x[];
extern int g_layer_y[];
extern int g_layer26_show;
extern int g_layer26_x;
extern int g_layer26_y;
extern int g_view_end;
extern int g_button_count;
extern int g_menu_cursor;
extern int g_menu_buttons_on;
extern int g_view_buttons_on;
extern int g_layer_data[];
extern int g_layer17_show;
extern int g_layer18_show;
extern int g_layer21_show;
extern int g_layer22_show;
extern int g_menu_layer_on[];
extern int g_button_text[];
extern int g_page_count[];
extern int g_page_buttons;
extern int g_top_page;
extern int g_view_button_text[];
extern int g_cd_button_text[];
extern int g_talk_pos;
extern int g_talk_now;
extern int g_text_time;
extern int g_text_key_wait;
extern int g_text_delay;
extern int g_talk_text[];
extern int g_text_skip;
extern int g_state;
extern int g_text_end;
extern int g_date_buf;
extern int g_date_format;
extern int g_gallery_text[];
extern int g_layer26_data;
extern int g_cd_text[];

// FUNCTION 0x4205A0
int menu_text_init(void)
{
    int p;
    int a;

    for (p = 0; p < 27; p++) {
        a = g_menu_layer[p];
        layer_create(g_menu_layer_w[p], g_menu_layer_h[p], a);
        g_layer_x[a * 7] = g_menu_layer_x[p];
        g_layer_y[a * 7] = g_menu_layer_y[p];
        g_layer_show[a * 7] = 0;
    }
    g_window_big = 0;
    layer_free(26);
}

// FUNCTION 0x42065A
int menu_text_caption(int a1)
{
    if (!a1) {
        layer_create(314, 218, 26);
        g_layer26_x = 24;
        g_layer26_y = 24;
        g_layer26_show = 1;
        return;
    }
    layer_free(26);
}

// FUNCTION 0x4206B0
int menu_text_window(void)
{
    if (!g_window_big) {
        layer_create(300, 420, 0);
        g_layer_x[0] = 28;
        g_layer_y[0] = 29;
        g_layer_show[0] = 0;
        g_window_big = 1;
        return;
    }
    layer_create(300, 160, 0);
    g_layer_x[0] = 28;
    g_layer_y[0] = 289;
    g_layer_show[0] = 0;
    g_window_big = 0;
}

// FUNCTION 0x420745
int menu_text_free(void)
{
    int p;

    for (p = 0; p < 27; p++) {
        layer_free(g_menu_layer[p]);
    }
}

// FUNCTION 0x420784
int menu_text_draw(void)
{
    int p;
    int a;

    for (p = 1; p < 17; p++) {
        g_layer_show[p * 7] = 0;
    }
    if (g_menu_buttons_on == 1) {
        for (p = 1; g_button_count + 1 > p; p++) {
            g_layer_show[p * 7] = 1;
        }
        if (g_menu_cursor < g_button_count) {
            a = g_menu_cursor + 1;
            g_layer_show[a * 7] = 0;
            g_layer_show[(a + 8) * 7] = 1;
        }
    }
    if (!g_view_buttons_on) {
        for (p = 17; p < 21; p++) {
            g_layer_show[p * 7] = 0;
        }
        for (p = 21; p < 26; p++) {
            g_layer_show[p * 7] = 0;
        }
    }
    if (g_view_buttons_on == 1) {
        for (p = 17; p < 21; p++) {
            g_layer_show[p * 7] = 1;
        }
        if (g_view_end == 1) {
            g_layer17_show = 0;
        }
        if (g_view_end == 2) {
            g_layer18_show = 0;
        }
    } else if (g_view_buttons_on == 2) {
        for (p = 21; p < 26; p++) {
            g_layer_show[p * 7] = 1;
        }
        if (g_view_end == 1) {
            g_layer21_show = 0;
        }
        if (g_view_end == 2) {
            g_layer22_show = 0;
        }
    }
    for (p = 0; p < 27; p++) {
        a = g_menu_layer[p];
        if (g_layer_show[a * 7] == 1 && g_layer_data[a * 7]) {
            screen_put_layer(g_layer_x[a * 7], g_layer_y[a * 7], 0, 0, g_layer_data[a * 7]);
        }
    }
}

// FUNCTION 0x420A42
int menu_set_page(int a1)
{
    int p;
    int a;

    g_button_count = g_page_count[a1];
    p = a1 * 32 + (int)&g_page_buttons;
    for (a = 1; g_button_count + 1 > a; a++) {
        layer_clear(g_menu_layer[a]);
        text_put(g_button_text[*(int *)p], 0, 0, 17, 19, 20, g_menu_layer[a]);
        layer_clear(g_menu_layer_on[a]);
        text_put(g_button_text[*(int *)p], 0, 0, 20, 21, 20, g_menu_layer_on[a]);
        p += 4;
    }
    if (!a1) {
        g_top_page = 1;
        return;
    }
    g_top_page = 0;
}

// FUNCTION 0x420B31
int view_text_buttons(void)
{
    int p;
    int a;

    a = 0;
    for (p = 17; p < 21; p++) {
        layer_clear(g_menu_layer[p]);
        text_put(g_view_button_text[a], 0, 0, 17, 16, 20, g_menu_layer[p]);
        a++;
    }
}

// FUNCTION 0x420BA2
int cd_text_buttons(void)
{
    int p;
    int a;

    a = 0;
    for (p = 21; p < 26; p++) {
        layer_clear(g_menu_layer[p]);
        text_put(g_cd_button_text[a], 0, 0, 17, 16, 20, g_menu_layer[p]);
        a++;
    }
}

// FUNCTION 0x420C13
int talk_step(void)
{
    int p;

    p = 0;
    if (!g_layer_show[0]) {
        return p;
    }
    if (!g_text_key_wait && timer_passed(g_text_delay, g_text_time) == 1) {
        p = 1;
        g_talk_pos += text_step(g_talk_now, 0, 0, g_talk_pos, 0);
    }
    return p;
}

// FUNCTION 0x420C96
int talk(int a1)
{
    int p;
    int a;
    unsigned char b;

    input_reset(0);
    g_text_key_wait = 0;
    layer_clear(0);
    g_layer_show[0] = 1;
    g_talk_pos = 0;
    face_set(1, 1);
    g_talk_now = g_talk_text[a1];
    while (1) {
        if (g_state == 9) {
            break;
        }
        input_get((int)&a, (int)&p, (int)&b);
        talk_step();
        face_blink();
        if (g_text_key_wait == 1) {
            face_set(0, 0);
        } else {
            face_set(0, 1);
        }
        menu_draw();
        if (b & 32) {
            if (!g_text_key_wait) {
                g_text_skip = 1;
            }
            g_text_key_wait = 0;
        }
        if (b & 16) {
            g_state = 9;
        }
        if (g_text_end == 1) {
            break;
        }
    }
    g_layer_show[0] = 0;
    face_set(1, 0);
    menu_draw();
}

// FUNCTION 0x420DC7
int talk_today(void)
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

    time_get((int)&d, (int)&p, (int)&b, (int)&g, (int)&e, (int)&f, (int)&c, (int)&h);
    a = p * 100 + b;
    switch (a) {
    case 101:
    case 110:
    case 115:
    case 125:
    case 211:
    case 214:
    case 222:
    case 228:
    case 301:
    case 303:
    case 314:
    case 320:
    case 401:
    case 412:
    case 418:
    case 429:
    case 503:
    case 505:
    case 509:
    case 531:
    case 601:
    case 622:
    case 624:
    case 626:
    case 702:
    case 707:
    case 710:
    case 720:
    case 802:
    case 803:
    case 815:
    case 825:
    case 902:
    case 915:
    case 918:
    case 923:
    case 1010:
    case 1015:
    case 1020:
    case 1031:
    case 1101:
    case 1103:
    case 1111:
    case 1123:
    case 1214:
    case 1223:
    case 1224:
    case 1225:
    case 1229:
    case 1230:
    case 1231:
        str_printf(g_date_buf, g_date_format, p, b, e, f);
        talk(300);
        break;
    }
    switch (a) {
    case 101:
        return talk(340);
    case 110:
        return talk(341);
    case 115:
        return talk(342);
    case 125:
        return talk(343);
    case 211:
        return talk(344);
    case 214:
        return talk(345);
    case 222:
        return talk(346);
    case 228:
        talk(347);
        return talk(348);
    case 301:
        return talk(349);
    case 303:
        talk(350);
        return talk(351);
    case 314:
        return talk(352);
    case 320:
        return talk(353);
    case 401:
        talk(354);
        talk(355);
        return talk(356);
    case 412:
        return talk(357);
    case 418:
        talk(358);
        return talk(359);
    case 429:
        return talk(360);
    case 503:
        return talk(361);
    case 505:
        talk(362);
        return talk(363);
    case 509:
        return talk(364);
    case 531:
        return talk(365);
    case 601:
        talk(366);
        return talk(367);
    case 622:
        return talk(368);
    case 624:
        return talk(369);
    case 626:
        talk(370);
        return talk(371);
    case 702:
        return talk(372);
    case 707:
        return talk(373);
    case 710:
        return talk(374);
    case 720:
        talk(375);
        return talk(376);
    case 802:
        return talk(377);
    case 803:
        return talk(378);
    case 815:
        return talk(379);
    case 825:
        talk(380);
        return talk(381);
    case 902:
        return talk(382);
    case 915:
        return talk(383);
    case 918:
        return talk(384);
    case 923:
        return talk(385);
    case 1010:
        return talk(386);
    case 1015:
        talk(387);
        return talk(388);
    case 1020:
        return talk(389);
    case 1031:
        return talk(390);
    case 1101:
        talk(391);
        return talk(392);
    case 1103:
        return talk(393);
    case 1111:
        return talk(394);
    case 1123:
        return talk(395);
    case 1214:
        return talk(396);
    case 1223:
        return talk(397);
    case 1224:
        talk(398);
        return talk(399);
    case 1225:
        talk(400);
        return talk(401);
    case 1229:
        talk(402);
        return talk(403);
    case 1230:
        talk(404);
        return talk(405);
    case 1231:
        return talk(406);
    }
    if (e != 3 && e != 4) {
        str_printf(g_date_buf, g_date_format, p, b, e, f);
        talk(300);
    }
    switch (e) {
    case 0:
        return talk(310);
    case 1:
        return talk(311);
    case 2:
        return talk(312);
    case 3:
        return talk(313);
    case 4:
        return talk(314);
    case 5:
        return talk(315);
    case 6:
        return talk(316);
    case 7:
        return talk(317);
    case 8:
        return talk(318);
    case 9:
        return talk(319);
    case 10:
        return talk(320);
    case 11:
        return talk(321);
    case 12:
        return talk(322);
    case 13:
        return talk(323);
    case 14:
        return talk(324);
    case 15:
        return talk(325);
    case 16:
        return talk(326);
    case 17:
        return talk(327);
    case 18:
        return talk(328);
    case 19:
        return talk(329);
    case 20:
        return talk(330);
    case 21:
        return talk(331);
    case 22:
        talk(332);
        return talk(333);
    case 23:
        return talk(334);
    }
}

// FUNCTION 0x421CC2
int gallery_caption(int a1, int a2, int a3)
{
    int p;

    if (!g_layer26_data) {
        return;
    }
    if (g_state == 9) {
        return;
    }
    g_text_key_wait = 0;
    layer_clear(26);
    p = g_gallery_text[a1];
    text_step(p, a2, a3, 0, 26);
}

// FUNCTION 0x421D2D
int cd_caption(int a1, int a2, int a3)
{
    int p;

    if (!g_layer_data[0]) {
        return;
    }
    if (g_state == 9) {
        return;
    }
    g_text_key_wait = 0;
    layer_clear(0);
    p = g_cd_text[a1];
    text_step(p, a2, a3, 0, 0);
}
