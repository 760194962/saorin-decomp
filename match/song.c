#include <windows.h>

int cd_play();
int cd_stop();
int fade_in();
int fade_out();
int input_get();
int layer_clear();
int layer_create();
int layer_free();
int menu_data_free();
int menu_data_load();
int menu_draw();
int menu_set_page();
int menu_text_free();
int menu_text_init();
int pal_apply();
int pal_fade();
int pal_load();
int pal_mask_all();
int pal_mask_off();
int pic_draw_all();
int pic_free();
int pic_load();
int screen_clear();
int screen_flip_rows();
int screen_put_layer();
int screen_show();
int str_printf();
int talk();
int text_step();
int timer_passed();
int timer_start();
int song_clear(void);
int song_draw(void);
int song_fade_in(int a1);
int song_fade_out(int a1);
int song_lyric(int a1, int a2, int a3, int a4);
int song_picture(int a1);
int song_sing(int a1, int a2, int a3);
int song_wait(int a1, int a2);

extern int g_hwnd;
extern int g_state;
extern int g_pic_opaque;
extern int g_pic_show;
extern int g_pic_x;
extern int g_pic_y;
extern int g_layer_show;
extern int g_layer_x;
extern int g_layer_y;
extern int g_layer_data;
extern int g_song_text[];
extern int g_text_key_wait;
extern int g_text_time;
extern int g_text_delay;
extern int g_text_end;
extern int g_pal_sem;
extern int g_text_dc;

// FUNCTION 0x4026C0
int song_show(int a1)
{
    int p;
    int a;
    int b[13];
    int c;
    int d;
    int e;

    g_state = 11;
    switch (a1) {
    case 0:
        c = 10;
        e = 17;
        for (d = 220; d <= 224; d++) {
            talk(d);
        }
        break;
    case 1:
        c = 6;
        e = 18;
        for (d = 225; d <= 228; d++) {
            talk(d);
        }
        break;
    case 2:
        c = 11;
        e = 19;
        for (d = 229; d <= 232; d++) {
            talk(d);
        }
        break;
    case 3:
        c = 0;
        e = 20;
        for (d = 233; d <= 235; d++) {
            talk(d);
        }
        break;
    }
    if (g_state == 9) {
        g_state = 10;
        return;
    }
    fade_out(5);
    screen_clear();
    screen_show();
    menu_text_free();
    menu_data_free();
    cd_stop(g_hwnd);
    pal_load("saorin01.pak", "saosys.c16");
    pal_apply();
    layer_create(640, 480, 0);
    g_layer_x = 0;
    g_layer_y = 0;
    g_layer_show = 1;
    str_printf((int)b, "song%03d.grp", c);
    pic_load("saorin05.pak", (int)b, 0);
    g_pic_show = 1;
    g_pic_opaque = 1;
    g_pic_x = 0;
    g_pic_y = 40;
    fade_out(0);
    song_draw();
    cd_play(g_hwnd, e);
    timer_start((int)&a);
    fade_in(5);
    switch (a1) {
    case 0:
        song_lyric(150, 230, 160, 0);
        song_lyric(154, 340, 360, 0);
        p = 3500;
        song_wait(p, a);
        p += 1500;
        song_lyric(0, 20, 380, 1);
        song_wait(p, a);
        p = 16460;
        song_sing(1, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(2, 20, 380, 1);
        song_wait(p, a);
        p = 29420;
        song_sing(3, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(4, 20, 380, 1);
        song_wait(p, a);
        p = 42380;
        song_sing(5, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(6, 20, 380, 1);
        song_wait(p, a);
        p = 55340;
        song_sing(7, 20, 380);
        song_picture(9);
        song_wait(p, a);
        p += 1500;
        song_lyric(8, 20, 380, 1);
        song_wait(p, a);
        p = 68300;
        song_sing(9, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(10, 20, 380, 1);
        song_wait(p, a);
        p = 81260;
        song_sing(11, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(12, 20, 380, 1);
        song_wait(p, a);
        p = 94220;
        song_sing(13, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(14, 20, 380, 1);
        song_wait(p, a);
        p = 0x1a2ac;
        song_sing(15, 20, 380);
        song_picture(8);
        song_wait(p, a);
        p += 1500;
        song_lyric(16, 20, 380, 1);
        song_wait(p, a);
        p = 0x1d54c;
        song_sing(17, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(18, 20, 380, 1);
        song_wait(p, a);
        p = 0x207ec;
        song_sing(19, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(20, 20, 380, 1);
        song_wait(p, a);
        p = 0x23a8c;
        song_sing(21, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(22, 20, 380, 1);
        song_wait(p, a);
        p = 0x26d2c;
        song_sing(23, 20, 380);
        song_wait(p, a);
        p += 12000;
        song_lyric(158, 370, 390, 1);
        song_wait(p, a);
        cd_stop(g_hwnd);
        break;
    case 1:
        song_lyric(151, 200, 160, 0);
        song_lyric(155, 340, 360, 0);
        p = 4700;
        song_wait(p, a);
        p += 1500;
        song_lyric(30, 20, 380, 1);
        song_wait(p, a);
        p = 16650;
        song_sing(31, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(32, 20, 380, 1);
        song_wait(p, a);
        p = 28600;
        song_sing(33, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(34, 20, 380, 1);
        song_wait(p, a);
        p = 40550;
        song_sing(35, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(36, 20, 380, 1);
        song_wait(p, a);
        p = 52000;
        song_sing(37, 20, 380);
        song_picture(4);
        song_wait(p, a);
        p += 2000;
        song_lyric(38, 20, 380, 1);
        song_wait(p, a);
        p = 64450;
        song_sing(39, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(40, 20, 380, 1);
        song_wait(p, a);
        p = 76400;
        song_sing(41, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(42, 20, 380, 1);
        song_wait(p, a);
        p = 88350;
        song_sing(43, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(44, 20, 380, 1);
        song_wait(p, a);
        p = 0x187cc;
        song_sing(45, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(46, 20, 380, 1);
        song_wait(p, a);
        p = 0x1b67a;
        song_sing(47, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(48, 20, 380, 1);
        song_wait(p, a);
        p = 0x1e334;
        song_sing(49, 20, 380);
        song_picture(7);
        song_wait(p, a);
        p += 2000;
        song_lyric(50, 20, 380, 1);
        song_wait(p, a);
        p = 0x213d6;
        song_sing(51, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(52, 20, 380, 1);
        song_wait(p, a);
        p = 0x24284;
        song_sing(53, 20, 380);
        song_wait(p, a);
        p += 6000;
        song_lyric(159, 370, 390, 1);
        song_wait(p, a);
        cd_stop(g_hwnd);
        break;
    case 2:
        song_lyric(152, 260, 160, 0);
        song_lyric(156, 340, 360, 0);
        p = 15900;
        song_wait(p, a);
        p += 1500;
        song_lyric(90, 20, 380, 1);
        song_wait(p, a);
        p = 24600;
        song_sing(91, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(92, 20, 380, 1);
        song_wait(p, a);
        p = 32575;
        song_sing(93, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(94, 20, 380, 1);
        song_wait(p, a);
        p = 41275;
        song_sing(95, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(96, 20, 380, 1);
        song_wait(p, a);
        p = 50338;
        song_sing(97, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(98, 20, 380, 1);
        song_wait(p, a);
        p = 58675;
        song_sing(99, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(100, 20, 380, 1);
        song_wait(p, a);
        p = 68100;
        song_sing(101, 20, 380);
        song_wait(p, a);
        p += 1500;
        p = 76800;
        song_clear();
        song_wait(p, a);
        p += 1500;
        song_lyric(102, 20, 380, 1);
        song_wait(p, a);
        p = 85500;
        song_sing(103, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(104, 20, 380, 1);
        song_wait(p, a);
        p = 93475;
        song_sing(105, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(106, 20, 380, 1);
        song_wait(p, a);
        p = 0x18f1f;
        song_sing(107, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(108, 20, 380, 1);
        song_wait(p, a);
        p = 0x1b286;
        song_sing(109, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(110, 20, 380, 1);
        song_wait(p, a);
        p = 0x1d317;
        song_sing(111, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(112, 20, 380, 1);
        song_wait(p, a);
        p = 0x1f7e8;
        song_sing(113, 20, 380);
        song_wait(p, a);
        p += 1500;
        p = 0x219e4;
        song_clear();
        song_picture(12);
        song_wait(p, a);
        p += 1500;
        song_lyric(114, 20, 380, 1);
        song_wait(p, a);
        p = 0x23be0;
        song_sing(115, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(116, 20, 380, 1);
        song_wait(p, a);
        p = 0x25b07;
        song_sing(117, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(118, 20, 380, 1);
        song_wait(p, a);
        p = 0x27d03;
        song_sing(119, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(120, 20, 380, 1);
        song_wait(p, a);
        p = 0x2a06a;
        song_sing(121, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(122, 20, 380, 1);
        song_wait(p, a);
        p = 0x2c0fb;
        song_sing(123, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(124, 20, 380, 1);
        song_wait(p, a);
        p = 0x2e5cc;
        song_sing(125, 20, 380);
        song_wait(p, a);
        p += 1500;
        p = 0x307c8;
        song_clear();
        song_picture(13);
        song_wait(p, a);
        p += 1500;
        song_lyric(126, 20, 380, 1);
        song_wait(p, a);
        p = 0x329c4;
        song_sing(127, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(128, 20, 380, 1);
        song_wait(p, a);
        p = 0x348eb;
        song_sing(129, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(130, 20, 380, 1);
        song_wait(p, a);
        p = 0x36ae7;
        song_sing(131, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(132, 20, 380, 1);
        song_wait(p, a);
        p = 0x38e4e;
        song_sing(133, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(134, 20, 380, 1);
        song_wait(p, a);
        p = 0x3aedf;
        song_sing(135, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(136, 20, 380, 1);
        song_wait(p, a);
        p = 0x3d246;
        song_sing(137, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(138, 20, 380, 1);
        song_wait(p, a);
        p = 0x3f2d7;
        song_sing(139, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(140, 20, 380, 1);
        song_wait(p, a);
        p = 0x417a8;
        song_sing(141, 20, 380);
        song_wait(p, a);
        p += 21000;
        song_lyric(160, 370, 390, 1);
        song_wait(p, a);
        cd_stop(g_hwnd);
        break;
    case 3:
        song_lyric(153, 140, 160, 0);
        song_lyric(157, 340, 360, 0);
        p = 3200;
        song_wait(p, a);
        p += 1500;
        song_lyric(60, 20, 380, 1);
        song_wait(p, a);
        p = 15911;
        song_sing(61, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(62, 20, 380, 1);
        song_wait(p, a);
        p = 27502;
        song_sing(63, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(64, 20, 380, 1);
        song_wait(p, a);
        p = 39466;
        song_sing(65, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(66, 20, 380, 1);
        song_wait(p, a);
        p = 53921;
        song_sing(67, 20, 380);
        song_picture(1);
        song_wait(p, a);
        p += 2000;
        song_lyric(68, 20, 380, 1);
        song_wait(p, a);
        p = 66385;
        song_sing(69, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(70, 20, 380, 1);
        song_wait(p, a);
        p = 78349;
        song_sing(71, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(72, 20, 380, 1);
        song_wait(p, a);
        p = 90313;
        song_sing(73, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(74, 20, 380, 1);
        song_wait(p, a);
        p = 0x19ab5;
        song_sing(75, 20, 380);
        song_picture(2);
        song_wait(p, a);
        p += 2000;
        song_lyric(76, 20, 380, 1);
        song_wait(p, a);
        p = 0x1cb65;
        song_sing(77, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(78, 20, 380, 1);
        song_wait(p, a);
        p = 0x1f8ac;
        song_sing(79, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(80, 20, 380, 1);
        song_wait(p, a);
        p = 0x22768;
        song_sing(81, 20, 380);
        song_wait(p, a);
        p += 1500;
        song_lyric(82, 20, 380, 1);
        song_wait(p, a);
        p = 0x26ef7;
        song_sing(83, 20, 380);
        song_wait(p, a);
        p += 4500;
        song_lyric(161, 370, 390, 1);
        song_wait(p, a);
        cd_stop(g_hwnd);
        break;
    }
    cd_stop(g_hwnd);
    fade_out(5);
    screen_clear();
    screen_show();
    pic_free(0);
    layer_free(0);
    cd_play(g_hwnd, 24);
    menu_data_load();
    menu_text_init();
    menu_set_page(9);
    fade_out(0);
    menu_draw();
    fade_in(5);
    g_state = 10;
}

// FUNCTION 0x4040C4
int song_wait(int a1, int a2)
{
    int p;
    int a;
    unsigned char b;

    while (1) {
        input_get((int)&a, (int)&p, (int)&b);
        if (b & 16) {
            g_state = 9;
        }
        if (g_state == 9) {
            return;
        }
        if (timer_passed(a1, a2) == 1) {
            return;
        }
    }
}

// FUNCTION 0x404132
int song_draw(void)
{
    int p;
    int a;
    unsigned char b;

    input_get((int)&a, (int)&p, (int)&b);
    if (b & 16) {
        g_state = 9;
    }
    if (g_state == 9) {
        return;
    }
    screen_clear();
    pic_draw_all();
    if (g_layer_show == 1) {
        if (g_layer_data) {
            screen_put_layer(g_layer_x, g_layer_y, 0, 0, g_layer_data);
        }
    }
    screen_flip_rows();
    screen_show();
}

// FUNCTION 0x4041C9
int song_clear(void)
{
    if (g_state == 9) {
        return;
    }
    layer_clear(0);
    song_draw();
}

// FUNCTION 0x4041F5
int song_lyric(int a1, int a2, int a3, int a4)
{
    int p;

    g_text_key_wait = 0;
    if (g_state == 9) {
        return;
    }
    if (a4 == 1) {
        layer_clear(0);
    }
    p = g_song_text[a1];
    text_step(p, a2, a3, 0, 0);
    song_draw();
}

// FUNCTION 0x40425D
int song_sing(int a1, int a2, int a3)
{
    int p;
    int a;

    p = g_song_text[a1];
    a = 0;
    g_text_key_wait = 0;
    while (1) {
        if (g_state == 9) {
            return;
        }
        if (timer_passed(g_text_delay, g_text_time) == 1) {
            a += text_step(p, a2, a3, a, 0);
        }
        if (g_text_end == 1) {
            return;
        }
        song_draw();
    }
}

// FUNCTION 0x4042F1
int song_picture(int a1)
{
    int p[13];

    if (g_state == 9) {
        return;
    }
    song_fade_out(1);
    screen_clear();
    if (g_layer_show == 1) {
        if (g_layer_data) {
            screen_put_layer(g_layer_x, g_layer_y, 0, 0, g_layer_data);
        }
    }
    screen_flip_rows();
    screen_show();
    str_printf((int)p, "song%03d.grp", a1);
    pic_load("saorin05.pak", (int)p, 0);
    g_pic_show = 1;
    g_pic_opaque = 1;
    g_pic_x = 0;
    g_pic_y = 40;
    song_fade_out(0);
    song_draw();
    song_fade_in(1);
}

// FUNCTION 0x4043CB
int song_fade_out(int a1)
{
    int p;
    int a;

    WaitForSingleObject(g_pal_sem, -1);
    pal_mask_all(1);
    for (a = 16; a < 32; a++) {
        pal_mask_off(a);
    }
    for (a = 0; a <= 255; a += 5) {
        timer_start((int)&p);
        pal_fade(g_text_dc, a, 15);
        while (1) {
            if (timer_passed(a1, p) == 1) {
                break;
            }
        }
    }
    ReleaseSemaphore(g_pal_sem, 1, 0);
}

// FUNCTION 0x404490
int song_fade_in(int a1)
{
    int p;
    int a;

    WaitForSingleObject(g_pal_sem, -1);
    pal_mask_all(1);
    for (a = 16; a < 32; a++) {
        pal_mask_off(a);
    }
    for (a = 255; a >= 0; a -= 5) {
        timer_start((int)&p);
        pal_fade(g_text_dc, a, 15);
        while (1) {
            if (timer_passed(a1, p) == 1) {
                break;
            }
        }
    }
    ReleaseSemaphore(g_pal_sem, 1, 0);
}
