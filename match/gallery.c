#include <windows.h>

int cd_caption();
int cd_play();
int cd_select();
int cd_stop();
int cd_text_buttons();
int fade_in();
int fade_out();
int gallery_caption();
int input_get();
int input_reset();
int menu_data_free();
int menu_data_load();
int menu_draw();
int menu_text_caption();
int menu_text_window();
int pic_draw_all();
int pic_free();
int pic_load();
int screen_clear();
int screen_flip_rows();
int screen_show();
int str_printf();
int talk();
int view_select();
int view_text_buttons();
int gallery_open(int a1, int a2, int a3);
int gallery_thumb(int a1, int a2, int a3);
int gallery_view(int a1, int a2, int a3, int a4, int a5, int a6);

extern int g_frame_on;
extern int g_view_end;
extern int g_state;
extern int g_menu_buttons_on;
extern int g_view_buttons_on;
extern int g_doujin_talk[];
extern int g_doujin_talk_count[];
extern int g_hwnd;
extern int g_cd_mode;
extern int g_layer_show;
extern int g_pic_opaque[];
extern int g_pic_show[];
extern int g_pic_x[];
extern int g_pic_y[];
extern int g_pic_data[];
extern int g_scroll_right;
extern int g_scroll_top;
extern int g_scroll_bottom;
extern int g_scroll_left;
extern int g_client_w;
extern int g_client_h;
extern int g_redraw;
extern int g_mouse_y;
extern int g_mouse_x;
extern int g_screen_w;
extern int g_screen_h;

// FUNCTION 0x41C080
int gallery_illust(void)
{
    int p[13];
    int a;
    int b;
    int c;

    g_state = 11;
    g_menu_buttons_on = 0;
    g_frame_on = 1;
    g_view_buttons_on = 1;
    g_view_end = 1;
    view_text_buttons();
    menu_text_caption(0);
    c = 2;
    a = 0;
    b = 10000;
    while (1) {
        if (g_state == 9) {
            break;
        }
        if (b != a) {
            b = a;
            str_printf((int)p, "ill%03d.grp", a * 2);
            gallery_thumb("saorin03.pak", (int)p, 0);
            gallery_caption(a, 10, 10);
        }
        c = view_select(c);
        menu_draw();
        switch (c) {
        case 0:
            a--;
            if (a <= 0) {
                a = 0;
                g_view_end = 1;
            } else {
                g_view_end = 0;
            }
            break;
        case 1:
            a++;
            if (a >= 23) {
                a = 23;
                g_view_end = 2;
            } else {
                g_view_end = 0;
            }
            break;
        case 2:
            fade_out(5);
            screen_clear();
            screen_show();
            menu_data_free();
            a = gallery_view(a, "saorin03.pak", "ill%03d.grp", 24, 1, 1);
            b = a;
            if (!a) {
                g_view_end = 1;
            } else if (a == 23) {
                g_view_end = 2;
            } else {
                g_view_end = 0;
            }
            menu_data_load();
            str_printf((int)p, "ill%03d.grp", a * 2);
            gallery_thumb("saorin03.pak", (int)p, 0);
            gallery_caption(a, 10, 10);
            fade_out(0);
            menu_draw();
            fade_in(5);
            break;
        }
        if (c == 3) {
            break;
        }
    }
    menu_text_caption(1);
    pic_free(0);
    g_view_buttons_on = 0;
    g_frame_on = 0;
    g_menu_buttons_on = 1;
    g_state = 10;
}

// FUNCTION 0x41C314
int gallery_doujin(void)
{
    int p;
    int a[13];
    int c;
    int b;
    int d;
    int e;
    int f;

    g_state = 11;
    g_menu_buttons_on = 0;
    g_frame_on = 1;
    g_view_buttons_on = 1;
    g_view_end = 1;
    view_text_buttons();
    f = 2;
    d = 0;
    e = 10000;
    while (1) {
        if (g_state == 9) {
            break;
        }
        if (e != d) {
            e = d;
            str_printf((int)a, "dou%03d.grp", d * 2);
            gallery_thumb("saorin02.pak", (int)a, 0);
        }
        f = view_select(f);
        menu_draw();
        switch (f) {
        case 0:
            d--;
            if (d <= 0) {
                d = 0;
                g_view_end = 1;
            } else {
                g_view_end = 0;
            }
            break;
        case 1:
            d++;
            if (d >= 12) {
                d = 12;
                g_view_end = 2;
            } else {
                g_view_end = 0;
            }
            break;
        case 2:
            g_view_buttons_on = 0;
            p = g_doujin_talk[d * 2];
            b = g_doujin_talk_count[d * 2] + p;
            for (c = p; b > c; c++) {
                talk(c);
            }
            g_view_buttons_on = 1;
            fade_out(5);
            screen_clear();
            screen_show();
            menu_data_free();
            d = gallery_view(d, "saorin02.pak", "dou%03d.grp", 13, 0, 1);
            e = d;
            if (!d) {
                g_view_end = 1;
            } else if (d == 12) {
                g_view_end = 2;
            } else {
                g_view_end = 0;
            }
            menu_data_load();
            str_printf((int)a, "dou%03d.grp", d * 2);
            gallery_thumb("saorin02.pak", (int)a, 0);
            fade_out(0);
            menu_draw();
            fade_in(5);
            break;
        }
        if (f == 3) {
            break;
        }
    }
    pic_free(0);
    g_view_buttons_on = 0;
    g_frame_on = 0;
    g_menu_buttons_on = 1;
    g_state = 10;
}

// FUNCTION 0x41C5D0
int gallery_janki(void)
{
    int p[13];
    int b;
    int a;
    int c;

    g_state = 11;
    g_menu_buttons_on = 0;
    g_frame_on = 1;
    g_view_buttons_on = 1;
    g_view_end = 1;
    view_text_buttons();
    c = 2;
    a = 0;
    b = 10000;
    while (1) {
        if (g_state == 9) {
            break;
        }
        if (a != b) {
            b = a;
            str_printf((int)p, "jns%03d.grp", a);
            gallery_thumb("saorin06.pak", (int)p, 0);
        }
        c = view_select(c);
        menu_draw();
        switch (c) {
        case 0:
            a--;
            if (a <= 0) {
                a = 0;
                g_view_end = 1;
            } else {
                g_view_end = 0;
            }
            break;
        case 1:
            a++;
            if (a >= 43) {
                a = 43;
                g_view_end = 2;
            } else {
                g_view_end = 0;
            }
            break;
        case 2:
            fade_out(5);
            screen_clear();
            screen_show();
            menu_data_free();
            a = gallery_view(a, "saorin07.pak", "jnk%03d.grp", 44, 1, 0);
            b = a;
            if (!a) {
                g_view_end = 1;
            } else if (a == 43) {
                g_view_end = 2;
            } else {
                g_view_end = 0;
            }
            menu_data_load();
            str_printf((int)p, "jns%03d.grp", a);
            gallery_thumb("saorin06.pak", (int)p, 0);
            fade_out(0);
            menu_draw();
            fade_in(5);
            break;
        }
        if (c == 3) {
            break;
        }
    }
    pic_free(0);
    g_view_buttons_on = 0;
    g_frame_on = 0;
    g_menu_buttons_on = 1;
    g_state = 10;
}

// FUNCTION 0x41C82C
int gallery_filsnown(void)
{
    int p[13];
    int a;
    int b;
    int c;

    g_state = 11;
    g_menu_buttons_on = 0;
    g_frame_on = 1;
    g_view_buttons_on = 1;
    g_view_end = 1;
    view_text_buttons();
    c = 2;
    a = 0;
    b = 10000;
    while (1) {
        if (g_state == 9) {
            break;
        }
        if (b != a) {
            b = a;
            str_printf((int)p, "fis%03d.grp", a);
            gallery_thumb("saorin08.pak", (int)p, 0);
        }
        c = view_select(c);
        menu_draw();
        switch (c) {
        case 0:
            a--;
            if (a <= 0) {
                a = 0;
                g_view_end = 1;
            } else {
                g_view_end = 0;
            }
            break;
        case 1:
            a++;
            if (a >= 48) {
                a = 48;
                g_view_end = 2;
            } else {
                g_view_end = 0;
            }
            break;
        case 2:
            fade_out(5);
            screen_clear();
            screen_show();
            menu_data_free();
            a = gallery_view(a, "saorin09.pak", "fil%03d.grp", 49, 1, 0);
            b = a;
            if (!a) {
                g_view_end = 1;
            } else if (a == 48) {
                g_view_end = 2;
            } else {
                g_view_end = 0;
            }
            menu_data_load();
            str_printf((int)p, "fis%03d.grp", a);
            gallery_thumb("saorin08.pak", (int)p, 0);
            fade_out(0);
            menu_draw();
            fade_in(5);
            break;
        }
        if (c == 3) {
            break;
        }
    }
    pic_free(0);
    g_view_buttons_on = 0;
    g_frame_on = 0;
    g_menu_buttons_on = 1;
    g_state = 10;
}

// FUNCTION 0x41CA88
int gallery_shizuku(void)
{
    int p[13];
    int a;
    int b;
    int c;

    g_state = 11;
    g_menu_buttons_on = 0;
    g_frame_on = 1;
    g_view_buttons_on = 1;
    g_view_end = 1;
    view_text_buttons();
    c = 2;
    a = 0;
    b = 10000;
    while (1) {
        if (g_state == 9) {
            break;
        }
        if (b != a) {
            b = a;
            str_printf((int)p, "sis%03d.grp", a);
            gallery_thumb("saorin10.pak", (int)p, 0);
        }
        c = view_select(c);
        menu_draw();
        switch (c) {
        case 0:
            a--;
            if (a <= 0) {
                a = 0;
                g_view_end = 1;
            } else {
                g_view_end = 0;
            }
            break;
        case 1:
            a++;
            if (a >= 17) {
                a = 17;
                g_view_end = 2;
            } else {
                g_view_end = 0;
            }
            break;
        case 2:
            fade_out(5);
            screen_clear();
            screen_show();
            menu_data_free();
            a = gallery_view(a, "saorin11.pak", "siz%03d.grp", 18, 1, 0);
            b = a;
            if (!a) {
                g_view_end = 1;
            } else if (a == 17) {
                g_view_end = 2;
            } else {
                g_view_end = 0;
            }
            menu_data_load();
            str_printf((int)p, "sis%03d.grp", a);
            gallery_thumb("saorin10.pak", (int)p, 0);
            fade_out(0);
            menu_draw();
            fade_in(5);
            break;
        }
        if (c == 3) {
            break;
        }
    }
    pic_free(0);
    g_view_buttons_on = 0;
    g_frame_on = 0;
    g_menu_buttons_on = 1;
    g_state = 10;
}

// FUNCTION 0x41CCE4
int gallery_kizuato(void)
{
    int p[13];
    int a;
    int b;
    int c;

    g_state = 11;
    g_menu_buttons_on = 0;
    g_frame_on = 1;
    g_view_buttons_on = 1;
    g_view_end = 1;
    view_text_buttons();
    c = 2;
    a = 0;
    b = 10000;
    while (1) {
        if (g_state == 9) {
            break;
        }
        if (b != a) {
            b = a;
            str_printf((int)p, "kis%03d.grp", a);
            gallery_thumb("saorin12.pak", (int)p, 0);
        }
        c = view_select(c);
        menu_draw();
        switch (c) {
        case 0:
            a--;
            if (a <= 0) {
                a = 0;
                g_view_end = 1;
            } else {
                g_view_end = 0;
            }
            break;
        case 1:
            a++;
            if (a >= 2) {
                a = 2;
                g_view_end = 2;
            } else {
                g_view_end = 0;
            }
            break;
        case 2:
            fade_out(5);
            screen_clear();
            screen_show();
            menu_data_free();
            a = gallery_view(a, "saorin13.pak", "kiz%03d.grp", 3, 1, 0);
            b = a;
            if (!a) {
                g_view_end = 1;
            } else if (a == 2) {
                g_view_end = 2;
            } else {
                g_view_end = 0;
            }
            menu_data_load();
            str_printf((int)p, "kis%03d.grp", a);
            gallery_thumb("saorin12.pak", (int)p, 0);
            fade_out(0);
            menu_draw();
            fade_in(5);
            break;
        }
        if (c == 3) {
            break;
        }
    }
    pic_free(0);
    g_view_buttons_on = 0;
    g_frame_on = 0;
    g_menu_buttons_on = 1;
    g_state = 10;
}

// FUNCTION 0x41CF40
int gallery_fils2(void)
{
    int p[13];
    int a;
    int b;
    int c;

    g_state = 11;
    g_menu_buttons_on = 0;
    g_frame_on = 1;
    g_view_buttons_on = 1;
    g_view_end = 1;
    view_text_buttons();
    c = 2;
    a = 0;
    b = 10000;
    while (1) {
        if (g_state == 9) {
            break;
        }
        if (b != a) {
            b = a;
            str_printf((int)p, "fs2%03d.grp", a);
            gallery_thumb("saorin14.pak", (int)p, 0);
        }
        c = view_select(c);
        menu_draw();
        switch (c) {
        case 0:
            a--;
            if (a <= 0) {
                a = 0;
                g_view_end = 1;
            } else {
                g_view_end = 0;
            }
            break;
        case 1:
            a++;
            if (a >= 9) {
                a = 9;
                g_view_end = 2;
            } else {
                g_view_end = 0;
            }
            break;
        case 2:
            fade_out(5);
            screen_clear();
            screen_show();
            menu_data_free();
            a = gallery_view(a, "saorin14.pak", "fi2%03d.grp", 10, 1, 0);
            b = a;
            if (!a) {
                g_view_end = 1;
            } else if (a == 9) {
                g_view_end = 2;
            } else {
                g_view_end = 0;
            }
            menu_data_load();
            str_printf((int)p, "fs2%03d.grp", a);
            gallery_thumb("saorin14.pak", (int)p, 0);
            fade_out(0);
            menu_draw();
            fade_in(5);
            break;
        }
        if (c == 3) {
            break;
        }
    }
    pic_free(0);
    g_view_buttons_on = 0;
    g_frame_on = 0;
    g_menu_buttons_on = 1;
    g_state = 10;
}

// FUNCTION 0x41D19C
int gallery_novel3(void)
{
    int p[13];
    int a;
    int b;
    int c;

    g_state = 11;
    g_menu_buttons_on = 0;
    g_frame_on = 1;
    g_view_buttons_on = 1;
    g_view_end = 1;
    view_text_buttons();
    c = 2;
    a = 0;
    b = 10000;
    while (1) {
        if (g_state == 9) {
            break;
        }
        if (b != a) {
            b = a;
            str_printf((int)p, "nvs%03d.grp", a);
            gallery_thumb("saorin15.pak", (int)p, 0);
        }
        c = view_select(c);
        menu_draw();
        switch (c) {
        case 0:
            a--;
            if (a <= 0) {
                a = 0;
                g_view_end = 1;
            } else {
                g_view_end = 0;
            }
            break;
        case 1:
            a++;
            if (a >= 11) {
                a = 11;
                g_view_end = 2;
            } else {
                g_view_end = 0;
            }
            break;
        case 2:
            fade_out(5);
            screen_clear();
            screen_show();
            menu_data_free();
            a = gallery_view(a, "saorin15.pak", "nvb%03d.grp", 12, 1, 0);
            b = a;
            if (!a) {
                g_view_end = 1;
            } else if (a == 11) {
                g_view_end = 2;
            } else {
                g_view_end = 0;
            }
            menu_data_load();
            str_printf((int)p, "nvs%03d.grp", a);
            gallery_thumb("saorin15.pak", (int)p, 0);
            fade_out(0);
            menu_draw();
            fade_in(5);
            break;
        }
        if (c == 3) {
            break;
        }
    }
    pic_free(0);
    g_view_buttons_on = 0;
    g_frame_on = 0;
    g_menu_buttons_on = 1;
    g_state = 10;
}

// FUNCTION 0x41D3F8
int gallery_news(void)
{
    int p[13];
    int a;
    int b;
    int c;

    g_state = 11;
    g_menu_buttons_on = 0;
    g_frame_on = 1;
    g_view_buttons_on = 1;
    g_view_end = 1;
    view_text_buttons();
    menu_text_caption(0);
    c = 2;
    a = 0;
    b = 10000;
    while (1) {
        if (g_state == 9) {
            break;
        }
        if (b != a) {
            b = a;
            str_printf((int)p, "nes%03d.grp", a);
            gallery_thumb("saorin16.pak", (int)p, 0);
            gallery_caption(a + 30, 10, 10);
        }
        c = view_select(c);
        menu_draw();
        switch (c) {
        case 0:
            a--;
            if (a <= 0) {
                a = 0;
                g_view_end = 1;
            } else {
                g_view_end = 0;
            }
            break;
        case 1:
            a++;
            if (a >= 7) {
                a = 7;
                g_view_end = 2;
            } else {
                g_view_end = 0;
            }
            break;
        case 2:
            g_view_buttons_on = 0;
            talk(a + 440);
            g_view_buttons_on = 1;
            fade_out(5);
            screen_clear();
            screen_show();
            menu_data_free();
            a = gallery_view(a, "saorin16.pak", "new%03d.grp", 8, 0, 0);
            b = a;
            if (!a) {
                g_view_end = 1;
            } else if (a == 7) {
                g_view_end = 2;
            } else {
                g_view_end = 0;
            }
            menu_data_load();
            str_printf((int)p, "nes%03d.grp", a);
            gallery_thumb("saorin16.pak", (int)p, 0);
            gallery_caption(a + 30, 10, 10);
            fade_out(0);
            menu_draw();
            fade_in(5);
            break;
        }
        if (c == 3) {
            break;
        }
    }
    menu_text_caption(1);
    pic_free(0);
    g_view_buttons_on = 0;
    g_frame_on = 0;
    g_menu_buttons_on = 1;
    g_state = 10;
}

// FUNCTION 0x41D6B3
int cd_player(void)
{
    int p;
    int a;
    int b;

    g_state = 11;
    g_menu_buttons_on = 0;
    g_view_buttons_on = 2;
    g_view_end = 0;
    g_cd_mode = 1;
    cd_text_buttons();
    menu_text_window();
    g_layer_show = 1;
    b = 2;
    p = 0;
    a = 10000;
    while (1) {
        if (g_state == 9) {
            break;
        }
        if (a != p) {
            cd_caption(p, 6, 10);
        }
        b = cd_select(b);
        menu_draw();
        switch (b) {
        case 0:
            if (--p < 0) {
                p = 45;
            }
            break;
        case 1:
            p++;
            if (p > 45) {
                p = 0;
            }
            break;
        case 2:
            cd_play(g_hwnd, p + 1);
            break;
        case 3:
            cd_stop(g_hwnd);
            break;
        }
        if (b == 4) {
            break;
        }
    }
    g_layer_show = 0;
    menu_text_window();
    g_cd_mode = 0;
    g_view_buttons_on = 0;
    g_menu_buttons_on = 1;
    g_state = 10;
}

// FUNCTION 0x41D836
int gallery_thumb(int a1, int a2, int a3)
{
    int p;
    int a;
    int b;

    pic_load(a1, a2, a3);
    g_pic_show[a3 * 9] = 1;
    g_pic_opaque[a3 * 9] = 1;
    g_pic_x[a3 * 9] = 24;
    g_pic_y[a3 * 9] = 24;
    if (g_pic_data[a3 * 9]) {
        b = g_pic_data[a3 * 9];
        p = *(unsigned short *)b;
        a = *(unsigned short *)(b + 2);
        g_pic_x[a3 * 9] = (314 - p >> 1) + 24;
        g_pic_y[a3 * 9] = (218 - a >> 1) + 24;
    }
}

// FUNCTION 0x41D90D
int gallery_view(int a1, int a2, int a3, int a4, int a5, int a6)
{
    int p;
    int a;
    int b[13];
    int c;
    unsigned char d;
    int e;
    int f;
    int g;
    unsigned char h;

    switch (a6) {
    case 0:
        e = a1;
        break;
    case 1:
        e = a1 * 2 + 1;
        break;
    default:
        e = a1;
        break;
    }
    str_printf((int)b, a3, e);
    gallery_open(a2, (int)b, 0);
    input_reset(0);
    p = 1;
    while (1) {
        if (g_state == 9) {
            break;
        }
        input_get((int)&f, (int)&d, (int)&h);
        g = g_screen_w * g_mouse_x / g_client_w;
        a = g_screen_h * g_mouse_y / g_client_h;
        if (g >= 0 && (g <= 639 && (a >= 0 && a <= 63))) {
            d = d | 1;
        }
        if (g >= 0 && (g <= 639 && (a >= 416 && a <= 479))) {
            d = d | 4;
        }
        if (g >= 0 && (g <= 63 && (a >= 0 && a <= 479))) {
            d = d | 8;
        }
        if (g >= 576 && (g <= 639 && (a >= 0 && a <= 479))) {
            d = d | 2;
        }
        if (h & 32) {
            if (!a5) {
                break;
            } else if (a4 - 1 <= a1) {
                a1 = a4 - 1;
                break;
            } else {
                a1++;
                fade_out(5);
                screen_clear();
                screen_show();
                switch (a6) {
                case 0:
                    e = a1;
                    break;
                case 1:
                    e = a1 * 2 + 1;
                    break;
                default:
                    e = a1;
                    break;
                }
                str_printf((int)b, a3, e);
                gallery_open(a2, (int)b, 0);
                input_reset(0);
            }
        }
        if (h & 16) {
            break;
        }
        if (d & 1) {
            for (c = 0; c < 16; c++) {
                if (g_pic_y[0] < g_scroll_top) {
                    g_pic_y[0]++;
                    p = 1;
                } else {
                    break;
                }
            }
        }
        if (d & 4) {
            for (c = 0; c < 16; c++) {
                if (g_pic_y[0] > g_scroll_bottom) {
                    g_pic_y[0]--;
                    p = 1;
                } else {
                    break;
                }
            }
        }
        if (d & 8) {
            for (c = 0; c < 16; c++) {
                if (g_pic_x[0] < g_scroll_left) {
                    g_pic_x[0]++;
                    p = 1;
                } else {
                    break;
                }
            }
        }
        if (d & 2) {
            for (c = 0; c < 16; c++) {
                if (g_pic_x[0] > g_scroll_right) {
                    g_pic_x[0]--;
                    p = 1;
                } else {
                    break;
                }
            }
        }
        if (g_redraw == 1) {
            g_redraw = 0;
            p = 1;
        }
        if (p == 1) {
            p = 0;
            screen_clear();
            pic_draw_all();
            screen_flip_rows();
            screen_show();
        }
    }
    pic_free(0);
    fade_out(5);
    screen_clear();
    screen_show();
    g_state = 10;
    return a1;
}

// FUNCTION 0x41DD7A
int gallery_open(int a1, int a2, int a3)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    unsigned char g;

    pic_load(a1, a2, a3);
    fade_out(0);
    g_pic_show[a3 * 9] = 1;
    g_pic_opaque[a3 * 9] = 1;
    if (g_pic_data[a3 * 9]) {
        e = g_pic_data[a3 * 9];
        a = *(unsigned short *)e;
        b = *(unsigned short *)(e + 2);
    }
    if (a > 640) {
        g_pic_x[a3 * 9] = -(a - 640 >> 1);
        g_scroll_left = 0;
        g_scroll_right = -(a - 640);
    } else {
        g_pic_x[a3 * 9] = 640 - a >> 1;
        g_scroll_left = 640 - a >> 1;
        g_scroll_right = 640 - a >> 1;
    }
    if (b > 480) {
        g_pic_y[a3 * 9] = 0;
        g_scroll_top = 0;
        g_scroll_bottom = -(b - 480);
    } else {
        g_pic_y[a3 * 9] = 480 - b >> 1;
        g_scroll_top = 480 - b >> 1;
        g_scroll_bottom = 480 - b >> 1;
    }
    pic_draw_all();
    screen_flip_rows();
    screen_show();
    fade_in(5);
    if (b > 480) {
        p = 0;
        input_reset(0);
        while (1) {
            if (g_state == 9) {
                return;
            }
            input_get((int)&f, (int)&d, (int)&g);
            if (g & 32) {
                return;
            }
            if (g & 16) {
                g_state = 9;
                return;
            }
            for (c = 0; c < 16; c++) {
                if (g_pic_y[a3 * 9] > g_scroll_bottom) {
                    g_pic_y[a3 * 9]--;
                } else {
                    p = 1;
                }
            }
            screen_clear();
            pic_draw_all();
            screen_flip_rows();
            screen_show();
            if (p == 1) {
                return;
            }
        }
    }
}
