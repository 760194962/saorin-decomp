#include <windows.h>

extern int pad0, pad1, pad2, pad3, pad4, pad5, pad6, pad7, pad8, pad9, pad10, pad11;     // moves the symbols that follow in the compiler's memory

int card_main();
int cd_door_close();
int cd_door_open();
int cd_play();
int cd_player();
int cd_stop();
int face_draw();
int face_set();
int fade_in();
int fade_out();
int gallery_doujin();
int gallery_fils2();
int gallery_filsnown();
int gallery_illust();
int gallery_janki();
int gallery_kizuato();
int gallery_news();
int gallery_novel3();
int gallery_shizuku();
int input_exit();
int input_get();
int input_reset();
int leaf_logo();
int manual_show();
int menu_data_free();
int menu_data_init();
int menu_data_load();
int menu_draw_back();
int menu_draw_buttons();
int menu_draw_frame();
int menu_draw_title();
int menu_draw_window();
int menu_load_wave();
int menu_select();
int menu_set_color();
int menu_set_page();
int menu_text_draw();
int menu_text_free();
int menu_text_init();
int menu_text_window();
int pak_load();
int pal_apply();
int pal_load();
int pic_draw_all();
int pic_free();
int pic_load();
int race_main();
int screen_clear();
int screen_flip_rows();
int screen_show();
int song_show();
int sprite_free();
int str_printf();
int talk();
int talk_today();
int title_show();
int view_draw_buttons();
int vote_draw();
int wave_free();
int wave_play();
int menu_card(void);
int menu_race(void);
int slide_show(int a1);
int slides_begin(void);
int slides_end(void);
int vote_kizuato(void);
int vote_shizuku(void);
int work_intro(int a1);
int work_picture(int a1);
int work_slides(int a1);
int work_story(int a1);

extern int g_menu_back_map;
extern int g_menu_spr;
extern int g_button_count;
extern int g_menu_cip;
extern int g_menu_back_cip;
extern int g_visited_news[];
extern int g_visited_scenario;
extern int g_visited_game;
extern int g_visited_corner;
extern int g_visited_illust;
extern int g_visited_song;
extern int g_visited_doujin;
extern int g_visited_works;
extern int g_visited_janki;
extern int g_visited_filsnown;
extern int g_visited_shizuku;
extern int g_visited_kizuato;
extern int g_visited_unmade;
extern int g_visited_vote;
extern int g_cursor[];
extern int g_cursor_talk;
extern int g_cursor_news;
extern int g_cursor_scenario;
extern int g_cursor_game;
extern int g_cursor_corner;
extern int g_cursor_works;
extern int g_cursor_vote;
extern int g_cursor_sub;
extern int g_cursor_song;
extern int g_hwnd;
extern int g_cd_mode;
extern int g_frame_on;
extern int g_menu_cursor;
extern int g_text_dc;
extern int g_vote_page;
extern int g_state;
extern int g_menu_color;
extern int g_window_on;
extern int g_menu_buttons_on;
extern int g_view_buttons_on;
extern int g_instance;
extern int g_vote_now[];
extern int g_shizuku_votes[];
extern int g_vote_now_1;
extern int g_shizuku_votes_1;
extern int g_vote_now_2;
extern int g_shizuku_votes_2;
extern int g_vote_now_3;
extern int g_vote_done;
extern int g_vote_done_1;
extern int g_vote_done_2;
extern int g_vote_done_3;
extern int g_vote_rank;
extern int g_vote_rank_1;
extern int g_vote_rank_2;
extern int g_vote_rank_3;
extern int g_ex_spr_mem;
extern int g_ex_spr;
extern int g_ex_cip_mem;
extern int g_ex_cip;
extern int g_kizuato_votes[];
extern int g_kizuato_votes_1;
extern int g_kizuato_votes_2;
extern int g_kizuato_votes_3;
extern int g_pic_opaque;
extern int g_pic_show;
extern int g_pic_x;
extern int g_pic_y;

// FUNCTION 0x40A770
int menu_draw(void)
{
    if (!g_menu_back_map || (!g_menu_back_cip || (!g_menu_spr || !g_menu_cip))) {
        return;
    }
    menu_draw_back();
    face_draw();
    menu_draw_title();
    menu_draw_window();
    view_draw_buttons();
    menu_draw_buttons(g_button_count);
    vote_draw();
    menu_draw_frame();
    pic_draw_all();
    menu_text_draw();
    screen_flip_rows();
    screen_show();
}

// さおりんと一緒
// 画面を２５６色モードにして 再起動してください。
// さおりんと一緒
// 画面を２５６色モードにして 再起動してください。
// さおりんと一緒
// ミュージックＣＤと入れ替えてください。
// さおりんと一緒
// 「さおりんと一緒」のＣＤと入れ替えてください。
// さおりんと一緒
// さおりんと一緒を終了しますか？
// FUNCTION 0x40A7F9
int menu_main(void)
{
    int p;
    int a;

    g_state = 10;
    menu_data_init();
    if (GetDeviceCaps(g_text_dc, 12) != 8) {
        return MessageBoxA(g_hwnd, "\x89\xe6\x96\xca\x82\xf0\x82Q\x82T\x82U\x90" "F\x83\x82\x81[\x83h\x82\xc9\x82\xb5\x82\xc4\n\x8d\xc4\x8bN\x93\xae\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81" "B", "\x82\xb3\x82\xa8\x82\xe8\x82\xf1\x82\xc6\x88\xea\x8f\x8f", 0);
    }
    leaf_logo();
    if (g_state == 9) {
        return;
    }
    cd_play(g_hwnd, 23);
    title_show();
    if (g_state == 9) {
        return;
    }
    cd_play(g_hwnd, 12);
    g_menu_color = 0;
    menu_data_load();
    menu_text_init();
    fade_out(0);
    face_set(1, 0);
    menu_set_page(0);
    g_menu_buttons_on = 1;
    g_frame_on = 0;
    g_window_on = 1;
    g_vote_page = 0;
    g_view_buttons_on = 0;
    g_cd_mode = 0;
    menu_draw();
    fade_in(5);
    for (a = 0; a < 20; a++) {
        g_cursor[a] = 0;
    }
    for (a = 0; a < 20; a++) {
        g_visited_news[a] = 0;
    }
    g_state = 11;
    talk_today();
    g_state = 10;
    while (1) {
        if (g_state == 9) {
            break;
        }
        menu_set_page(0);
        g_cursor[0] = menu_select(g_cursor[0]);
        if (g_state == 9) {
            break;
        }
        switch (g_cursor[0]) {
        case 0:
            p = 0;
            g_cursor_talk = 0;
            while (1) {
                menu_set_page(1);
                g_cursor_talk = menu_select(g_cursor_talk);
                if (g_state == 9) {
                    break;
                }
                switch (g_cursor_talk) {
                case 0:
                    g_state = 11;
                    talk_today();
                    g_state = 10;
                    break;
                case 1:
                    manual_show(0);
                    break;
                case 2:
                    g_menu_color++;
                    if (g_menu_color == 10) {
                        g_menu_color = 0;
                    }
                    menu_set_color(g_menu_color);
                    break;
                case 3:
                    p = 1;
                    break;
                }
                if (p == 1) {
                    break;
                }
            }
            break;
        case 1:
            p = 0;
            g_cursor_news = 0;
            while (1) {
                menu_set_page(2);
                if (!g_visited_news[0]) {
                    g_menu_cursor = 0;
                    g_visited_news[0] = 1;
                    g_state = 11;
                    for (a = 430; a <= 438; a++) {
                        talk(a);
                    }
                    g_state = 10;
                }
                g_cursor_news = menu_select(g_cursor_news);
                if (g_state == 9) {
                    break;
                }
                switch (g_cursor_news) {
                case 0:
                    g_state = 11;
                    for (a = 430; a <= 438; a++) {
                        talk(a);
                    }
                    g_state = 10;
                    break;
                case 1:
                    gallery_news();
                    break;
                case 2:
                    p = 1;
                    break;
                }
                if (p == 1) {
                    break;
                }
            }
            break;
        case 2:
            p = 0;
            g_cursor_scenario = 0;
            while (1) {
                menu_set_page(3);
                if (!g_visited_scenario) {
                    g_menu_cursor = 0;
                    g_visited_scenario = 1;
                    g_state = 11;
                    for (a = 420; a <= 422; a++) {
                        talk(a);
                    }
                    g_state = 10;
                }
                g_cursor_scenario = menu_select(g_cursor_scenario);
                if (g_state == 9) {
                    break;
                }
                switch (g_cursor_scenario) {
                case 0:
                    g_state = 11;
                    for (a = 420; a <= 422; a++) {
                        talk(a);
                    }
                    g_state = 10;
                    break;
                case 1:
                    manual_show(1);
                    break;
                case 2:
                    p = 1;
                    break;
                }
                if (p == 1) {
                    break;
                }
            }
            break;
        case 3:
            p = 0;
            g_cursor_game = 0;
            while (1) {
                menu_set_page(4);
                if (!g_visited_game) {
                    g_menu_cursor = 0;
                    g_visited_game = 1;
                    g_state = 11;
                    for (a = 185; a <= 187; a++) {
                        talk(a);
                    }
                    g_state = 10;
                }
                g_cursor_game = menu_select(g_cursor_game);
                if (g_state == 9) {
                    break;
                }
                switch (g_cursor_game) {
                case 0:
                    g_state = 11;
                    for (a = 185; a <= 187; a++) {
                        talk(a);
                    }
                    g_state = 10;
                    break;
                case 1:
                    manual_show(2);
                    break;
                case 2:
                    menu_race();
                    break;
                case 3:
                    menu_card();
                    break;
                case 4:
                    p = 1;
                    break;
                }
                if (p == 1) {
                    break;
                }
            }
            break;
        case 4:
            cd_play(g_hwnd, 24);
            p = 0;
            g_cursor_corner = 0;
            while (1) {
                menu_set_page(5);
                if (!g_visited_corner) {
                    g_menu_cursor = 0;
                    g_visited_corner = 1;
                    g_state = 11;
                    for (a = 192; a <= 194; a++) {
                        talk(a);
                    }
                    g_state = 10;
                }
                g_cursor_corner = menu_select(g_cursor_corner);
                if (g_state == 9) {
                    break;
                }
                switch (g_cursor_corner) {
                case 0:
                    g_state = 11;
                    for (a = 192; a <= 194; a++) {
                        talk(a);
                    }
                    g_state = 10;
                    break;
                case 1:
                    p = 0;
                    g_cursor_sub = 0;
                    while (1) {
                        menu_set_page(11);
                        if (!g_visited_illust) {
                            g_menu_cursor = 0;
                            g_visited_illust = 1;
                            g_state = 11;
                            for (a = 215; a <= 217; a++) {
                                talk(a);
                            }
                            g_state = 10;
                        }
                        g_cursor_sub = menu_select(g_cursor_sub);
                        if (g_state == 9) {
                            break;
                        }
                        switch (g_cursor_sub) {
                        case 0:
                            g_state = 11;
                            for (a = 215; a <= 217; a++) {
                                talk(a);
                            }
                            g_state = 10;
                            break;
                        case 1:
                            gallery_illust();
                            break;
                        case 2:
                            p = 1;
                            break;
                        }
                        if (p == 1) {
                            break;
                        }
                    }
                    p = 0;
                    menu_set_page(5);
                    break;
                case 2:
                    p = 0;
                    g_cursor_song = 0;
                    while (1) {
                        menu_set_page(9);
                        if (!g_visited_song) {
                            g_menu_cursor = 0;
                            g_visited_song = 1;
                            g_state = 11;
                            for (a = 195; a <= 198; a++) {
                                talk(a);
                            }
                            g_state = 10;
                        }
                        g_cursor_song = menu_select(g_cursor_song);
                        if (g_state == 9) {
                            break;
                        }
                        switch (g_cursor_song) {
                        case 0:
                            g_state = 11;
                            for (a = 195; a <= 198; a++) {
                                talk(a);
                            }
                            g_state = 10;
                            break;
                        case 1:
                            song_show(0);
                            break;
                        case 2:
                            song_show(1);
                            break;
                        case 3:
                            song_show(2);
                            break;
                        case 4:
                            song_show(3);
                            break;
                        case 5:
                            p = 1;
                            break;
                        }
                        if (p == 1) {
                            break;
                        }
                    }
                    p = 0;
                    menu_set_page(5);
                    break;
                case 3:
                    p = 0;
                    g_cursor_sub = 0;
                    while (1) {
                        menu_set_page(11);
                        if (!g_visited_doujin) {
                            g_menu_cursor = 0;
                            g_visited_doujin = 1;
                            g_state = 11;
                            for (a = 203; a <= 208; a++) {
                                talk(a);
                            }
                            g_state = 10;
                        }
                        g_cursor_sub = menu_select(g_cursor_sub);
                        if (g_state == 9) {
                            break;
                        }
                        switch (g_cursor_sub) {
                        case 0:
                            g_state = 11;
                            for (a = 203; a <= 208; a++) {
                                talk(a);
                            }
                            g_state = 10;
                            break;
                        case 1:
                            gallery_doujin();
                            break;
                        case 2:
                            p = 1;
                            break;
                        }
                        if (p == 1) {
                            break;
                        }
                    }
                    p = 0;
                    menu_set_page(5);
                    break;
                case 4:
                    g_state = 11;
                    for (a = 209; a <= 214; a++) {
                        talk(a);
                    }
                    g_state = 10;
                    break;
                case 5:
                    p = 1;
                    break;
                }
                if (p == 1) {
                    break;
                }
            }
            cd_play(g_hwnd, 12);
            break;
        case 5:
            p = 0;
            g_cursor_works = 0;
            while (1) {
                menu_set_page(6);
                if (!g_visited_works) {
                    g_menu_cursor = 0;
                    g_visited_works = 1;
                    g_state = 11;
                    for (a = 188; a <= 191; a++) {
                        talk(a);
                    }
                    g_state = 10;
                }
                g_cursor_works = menu_select(g_cursor_works);
                if (g_state == 9) {
                    break;
                }
                switch (g_cursor_works) {
                case 0:
                    g_state = 11;
                    for (a = 188; a <= 191; a++) {
                        talk(a);
                    }
                    g_state = 10;
                    break;
                case 1:
                    cd_play(g_hwnd, 13);
                    p = 0;
                    g_cursor_sub = 0;
                    while (1) {
                        menu_set_page(8);
                        if (!g_visited_janki) {
                            g_menu_cursor = 0;
                            g_visited_janki = 1;
                            work_intro(0);
                        }
                        g_cursor_sub = menu_select(g_cursor_sub);
                        if (g_state == 9) {
                            break;
                        }
                        switch (g_cursor_sub) {
                        case 0:
                            work_intro(0);
                            break;
                        case 1:
                            work_slides(0);
                            break;
                        case 2:
                            work_story(0);
                            break;
                        case 3:
                            gallery_janki();
                            break;
                        case 4:
                            p = 1;
                            break;
                        }
                        if (p == 1) {
                            break;
                        }
                    }
                    p = 0;
                    menu_set_page(6);
                    cd_play(g_hwnd, 12);
                    break;
                case 2:
                    cd_play(g_hwnd, 14);
                    p = 0;
                    g_cursor_sub = 0;
                    while (1) {
                        menu_set_page(8);
                        if (!g_visited_filsnown) {
                            g_menu_cursor = 0;
                            g_visited_filsnown = 1;
                            work_intro(1);
                        }
                        g_cursor_sub = menu_select(g_cursor_sub);
                        if (g_state == 9) {
                            break;
                        }
                        switch (g_cursor_sub) {
                        case 0:
                            work_intro(1);
                            break;
                        case 1:
                            work_slides(1);
                            break;
                        case 2:
                            work_story(1);
                            break;
                        case 3:
                            gallery_filsnown();
                            break;
                        case 4:
                            p = 1;
                            break;
                        }
                        if (p == 1) {
                            break;
                        }
                    }
                    p = 0;
                    menu_set_page(6);
                    cd_play(g_hwnd, 12);
                    break;
                case 3:
                    cd_play(g_hwnd, 4);
                    p = 0;
                    g_cursor_sub = 0;
                    while (1) {
                        menu_set_page(12);
                        if (!g_visited_shizuku) {
                            g_menu_cursor = 0;
                            g_visited_shizuku = 1;
                            work_intro(2);
                        }
                        g_cursor_sub = menu_select(g_cursor_sub);
                        if (g_state == 9) {
                            break;
                        }
                        switch (g_cursor_sub) {
                        case 0:
                            work_intro(2);
                            break;
                        case 1:
                            work_slides(2);
                            break;
                        case 2:
                            work_story(2);
                            break;
                        case 3:
                            gallery_shizuku();
                            break;
                        case 4:
                            p = 1;
                            break;
                        }
                        if (p == 1) {
                            break;
                        }
                    }
                    p = 0;
                    menu_set_page(6);
                    cd_play(g_hwnd, 12);
                    break;
                case 4:
                    cd_play(g_hwnd, 16);
                    p = 0;
                    g_cursor_sub = 0;
                    while (1) {
                        menu_set_page(12);
                        if (!g_visited_kizuato) {
                            g_menu_cursor = 0;
                            g_visited_kizuato = 1;
                            work_intro(3);
                        }
                        g_cursor_sub = menu_select(g_cursor_sub);
                        if (g_state == 9) {
                            break;
                        }
                        switch (g_cursor_sub) {
                        case 0:
                            work_intro(3);
                            break;
                        case 1:
                            work_slides(3);
                            break;
                        case 2:
                            work_story(3);
                            break;
                        case 3:
                            gallery_kizuato();
                            break;
                        case 4:
                            p = 1;
                            break;
                        }
                        if (p == 1) {
                            break;
                        }
                    }
                    p = 0;
                    menu_set_page(6);
                    cd_play(g_hwnd, 12);
                    break;
                case 5:
                    p = 0;
                    g_cursor_sub = 0;
                    while (1) {
                        menu_set_page(10);
                        if (!g_visited_unmade) {
                            g_menu_cursor = 0;
                            g_visited_unmade = 1;
                            g_state = 11;
                            for (a = 423; a <= 429; a++) {
                                talk(a);
                            }
                            g_state = 10;
                        }
                        g_cursor_sub = menu_select(g_cursor_sub);
                        if (g_state == 9) {
                            break;
                        }
                        switch (g_cursor_sub) {
                        case 0:
                            g_state = 11;
                            for (a = 423; a <= 429; a++) {
                                talk(a);
                            }
                            g_state = 10;
                            break;
                        case 1:
                            gallery_fils2();
                            break;
                        case 2:
                            gallery_novel3();
                            break;
                        case 3:
                            p = 1;
                            break;
                        }
                        if (p == 1) {
                            break;
                        }
                    }
                    p = 0;
                    menu_set_page(6);
                    break;
                case 6:
                    cd_stop(g_hwnd);
                    cd_door_open(g_hwnd);
                    if (MessageBoxA(g_hwnd, "\x83~\x83\x85\x81[\x83W\x83" "b\x83N\x82" "b\x82" "c\x82\xc6\x93\xfc\x82\xea\x91\xd6\x82\xa6\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81" "B", "\x82\xb3\x82\xa8\x82\xe8\x82\xf1\x82\xc6\x88\xea\x8f\x8f", 1) == 1) {
                        cd_door_close(g_hwnd);
                        cd_player();
                        cd_stop(g_hwnd);
                        cd_door_open(g_hwnd);
                        MessageBoxA(g_hwnd, "\x81u\x82\xb3\x82\xa8\x82\xe8\x82\xf1\x82\xc6\x88\xea\x8f\x8f\x81v\x82\xcc\x82" "b\x82" "c\x82\xc6\x93\xfc\x82\xea\x91\xd6\x82\xa6\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81" "B", "\x82\xb3\x82\xa8\x82\xe8\x82\xf1\x82\xc6\x88\xea\x8f\x8f", 0);
                    }
                    cd_door_close(g_hwnd);
                    cd_play(g_hwnd, 12);
                    break;
                case 7:
                    p = 1;
                    break;
                }
                if (p == 1) {
                    break;
                }
            }
            break;
        case 6:
            cd_play(g_hwnd, 15);
            p = 0;
            g_cursor_vote = 0;
            while (1) {
                menu_set_page(7);
                if (!g_visited_vote) {
                    g_menu_cursor = 0;
                    g_visited_vote = 1;
                    g_state = 11;
                    for (a = 180; a <= 184; a++) {
                        talk(a);
                    }
                    g_state = 10;
                }
                g_cursor_vote = menu_select(g_cursor_vote);
                if (g_state == 9) {
                    break;
                }
                switch (g_cursor_vote) {
                case 0:
                    g_state = 11;
                    for (a = 180; a <= 184; a++) {
                        talk(a);
                    }
                    g_state = 10;
                    break;
                case 1:
                    vote_shizuku();
                    break;
                case 2:
                    vote_kizuato();
                    break;
                case 3:
                    p = 1;
                    break;
                }
                if (p == 1) {
                    break;
                }
            }
            cd_play(g_hwnd, 12);
            break;
        case 7:
            if (MessageBoxA(g_hwnd, "\x82\xb3\x82\xa8\x82\xe8\x82\xf1\x82\xc6\x88\xea\x8f\x8f\x82\xf0\x8fI\x97\xb9\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81H", "\x82\xb3\x82\xa8\x82\xe8\x82\xf1\x82\xc6\x88\xea\x8f\x8f", 1) == 1) {
                g_state = 9;
            }
            break;
        }
    }
    fade_out(5);
    screen_clear();
    screen_show();
    menu_text_free();
    menu_data_free();
    cd_stop(g_hwnd);
    input_exit();
}

// FUNCTION 0x40BF18
int menu_race(void)
{
    int p;

    g_state = 11;
    fade_out(5);
    screen_clear();
    screen_show();
    menu_text_free();
    menu_data_free();
    cd_stop(g_hwnd);
    p = LoadMenuA(g_instance, 103);
    SetMenu(g_hwnd, p);
    race_main();
    p = LoadMenuA(g_instance, 101);
    SetMenu(g_hwnd, p);
    cd_play(g_hwnd, 12);
    menu_data_load();
    menu_text_init();
    menu_set_page(4);
    fade_out(0);
    menu_draw();
    fade_in(5);
    g_state = 10;
}

// FUNCTION 0x40BFEA
int menu_card(void)
{
    int p;

    g_state = 11;
    fade_out(5);
    screen_clear();
    screen_show();
    menu_text_free();
    menu_data_free();
    cd_stop(g_hwnd);
    p = LoadMenuA(g_instance, 102);
    SetMenu(g_hwnd, p);
    card_main();
    p = LoadMenuA(g_instance, 101);
    SetMenu(g_hwnd, p);
    cd_play(g_hwnd, 12);
    menu_data_load();
    menu_text_init();
    menu_set_page(4);
    fade_out(0);
    menu_draw();
    fade_in(5);
    g_state = 10;
}

// FUNCTION 0x40C0BC
int vote_shizuku(void)
{
    int p;
    int a;
    int b;
    int c;
    int d[1];
    int e;
    int f;
    int g;
    unsigned char h;

    g_state = 11;
    p = 0;
    a = 0;
    d[0] = menu_load_wave(0, 0);
    c = menu_load_wave(1, 1);
    b = menu_load_wave(4, 1);
    if (pak_load("saorin01.pak", "saochara.spr", 1, (int)&g_ex_spr_mem)) {
        g_ex_spr = GlobalLock(g_ex_spr_mem);
    }
    if (pak_load("saorin01.pak", "saochara.cip", 1, (int)&g_ex_spr_mem + 8)) {
        g_ex_cip = GlobalLock(g_ex_cip_mem);
    }
    pal_load("saorin01.pak", "saochara.c16");
    pal_apply();
    g_menu_buttons_on = 0;
    g_vote_page = 1;
    g_vote_now[0] = 0;
    g_vote_now_1 = 0;
    g_vote_now_2 = 0;
    g_vote_now_3 = 0;
    g_vote_rank = 1;
    g_vote_rank_1 = 0;
    g_vote_rank_2 = 2;
    g_vote_rank_3 = 0;
    g_vote_done = 0;
    g_vote_done_1 = 0;
    g_vote_done_2 = 0;
    g_vote_done_3 = 0;
    talk(0);
    talk(1);
    talk(2);
    talk(3);
    talk(4);
    talk(5);
    wave_play(d[0], 0);
    while (1) {
        input_get((int)&g, (int)&f, (int)&h);
        if (h & 16) {
            g_state = 9;
        }
        if (g_state == 9) {
            break;
        }
        for (e = 0; e < 4; e++) {
            g_vote_now[e] += 2;
            if (g_shizuku_votes[e] <= g_vote_now[e]) {
                g_vote_now[e] = g_shizuku_votes[e];
            }
        }
        for (e = 0; e < 4; e++) {
            if (g_shizuku_votes[e] != g_vote_now[e]) {
                break;
            }
        }
        if (e == 4) {
            a = 1;
        }
        menu_draw();
        if (g_shizuku_votes[0] == g_vote_now[0] && p == 1 || (g_shizuku_votes_1 == g_vote_now_1 && p == 2 || g_shizuku_votes_2 == g_vote_now_2 && !p)) {
            wave_play(c, 0);
            if (!p) {
                talk(6);
                g_vote_done_2 = 1;
                talk(7);
                talk(8);
                talk(9);
                talk(10);
            }
            if (p == 1) {
                talk(11);
                g_vote_done = 1;
                talk(12);
                talk(13);
                talk(14);
                talk(15);
                talk(16);
            }
            if (p == 2) {
                talk(17);
                wave_play(b, 0);
                g_vote_done_1 = 1;
                talk(18);
                talk(19);
                talk(20);
                talk(21);
                talk(22);
                talk(23);
                talk(24);
                talk(25);
                talk(26);
            }
            p++;
            if (p < 3) {
                wave_play(d[0], 0);
            }
        }
        if (a == 1) {
            break;
        }
    }
    g_vote_page = 0;
    g_menu_buttons_on = 1;
    sprite_free((int)&g_ex_spr_mem);
    for (e = 0; e < 3; e++) {
        wave_free(d[e]);
    }
    g_state = 10;
}

// FUNCTION 0x40C54E
int vote_kizuato(void)
{
    int p;
    int a;
    int b;
    int c;
    int d[1];
    int e;
    int f;
    int g;
    unsigned char h;

    g_state = 11;
    p = 0;
    a = 0;
    d[0] = menu_load_wave(0, 0);
    c = menu_load_wave(1, 1);
    b = menu_load_wave(4, 1);
    if (pak_load("saorin01.pak", "saochara.spr", 1, (int)&g_ex_spr_mem)) {
        g_ex_spr = GlobalLock(g_ex_spr_mem);
    }
    if (pak_load("saorin01.pak", "saochara.cip", 1, (int)&g_ex_spr_mem + 8)) {
        g_ex_cip = GlobalLock(g_ex_cip_mem);
    }
    pal_load("saorin01.pak", "saochara.c16");
    pal_apply();
    g_menu_buttons_on = 0;
    g_vote_page = 2;
    g_vote_now[0] = 0;
    g_vote_now_1 = 0;
    g_vote_now_2 = 0;
    g_vote_now_3 = 0;
    g_vote_rank = 0;
    g_vote_rank_1 = 3;
    g_vote_rank_2 = 1;
    g_vote_rank_3 = 2;
    g_vote_done = 0;
    g_vote_done_1 = 0;
    g_vote_done_2 = 0;
    g_vote_done_3 = 0;
    talk(27);
    talk(1);
    talk(28);
    talk(29);
    talk(30);
    talk(31);
    wave_play(d[0], 0);
    while (1) {
        input_get((int)&g, (int)&f, (int)&h);
        if (h & 16) {
            g_state = 9;
        }
        if (g_state == 9) {
            break;
        }
        for (e = 0; e < 4; e++) {
            g_vote_now[e] += 2;
            if (g_kizuato_votes[e] <= g_vote_now[e]) {
                g_vote_now[e] = g_kizuato_votes[e];
            }
        }
        for (e = 0; e < 4; e++) {
            if (g_kizuato_votes[e] != g_vote_now[e]) {
                break;
            }
        }
        if (e == 4) {
            a = 1;
        }
        menu_draw();
        if (g_kizuato_votes[0] == g_vote_now[0] && p == 3 || (g_kizuato_votes_1 == g_vote_now_1 && !p || (g_kizuato_votes_2 == g_vote_now_2 && p == 2 || g_kizuato_votes_3 == g_vote_now_3 && p == 1))) {
            wave_play(c, 0);
            if (!p) {
                talk(32);
                g_vote_done_1 = 1;
                talk(33);
                talk(34);
                talk(35);
                talk(36);
                talk(37);
            }
            if (p == 1) {
                talk(38);
                g_vote_done_3 = 1;
                talk(39);
                talk(40);
                talk(41);
                talk(42);
                talk(43);
                talk(44);
            }
            if (p == 2) {
                talk(45);
                g_vote_done_2 = 1;
                talk(46);
                talk(47);
                talk(48);
                talk(49);
                talk(50);
            }
            if (p == 3) {
                talk(51);
                wave_play(b, 0);
                g_vote_done = 1;
                talk(52);
                talk(53);
                talk(54);
                talk(55);
                talk(56);
                talk(57);
                talk(58);
                talk(59);
                talk(60);
                talk(61);
            }
            p++;
            if (p < 4) {
                wave_play(d[0], 0);
            }
        }
        if (a == 1) {
            break;
        }
    }
    g_vote_page = 0;
    g_menu_buttons_on = 1;
    sprite_free((int)&g_ex_spr_mem);
    for (e = 0; e < 3; e++) {
        wave_free(d[e]);
    }
    g_state = 10;
}

// FUNCTION 0x40CA69
int work_intro(int a1)
{
    int p;
    int a;

    g_state = 11;
    switch (a1) {
    case 0:
        p = 0;
        break;
    case 1:
        p = 5;
        break;
    case 2:
        p = 10;
        break;
    case 3:
        p = 15;
        break;
    }
    g_menu_buttons_on = 0;
    g_frame_on = 1;
    work_picture(p);
    menu_draw();
    switch (a1) {
    case 0:
        for (a = 70; a <= 81; a++) {
            talk(a);
        }
        break;
    case 1:
        for (a = 90; a <= 98; a++) {
            talk(a);
        }
        break;
    case 2:
        for (a = 100; a <= 109; a++) {
            talk(a);
        }
        break;
    case 3:
        for (a = 110; a <= 117; a++) {
            talk(a);
        }
        break;
    }
    pic_free(0);
    g_frame_on = 0;
    g_menu_buttons_on = 1;
    g_state = 10;
}

// FUNCTION 0x40CC22
int work_slides(int a1)
{
    g_state = 11;
    switch (a1) {
    case 0:
        slides_begin();
        slide_show(1);
        slide_show(2);
        slide_show(3);
        slide_show(4);
        slides_end();
        break;
    case 1:
        slides_begin();
        slide_show(6);
        slide_show(7);
        slide_show(8);
        slide_show(9);
        slides_end();
        break;
    case 2:
        slides_begin();
        slide_show(11);
        slide_show(12);
        slide_show(13);
        slide_show(14);
        slides_end();
        break;
    case 3:
        slides_begin();
        slide_show(16);
        slide_show(17);
        slide_show(18);
        slide_show(19);
        slides_end();
        break;
    }
    pic_free(0);
    g_state = 10;
}

// FUNCTION 0x40CD5E
int work_story(int a1)
{
    int p;

    g_state = 11;
    switch (a1) {
    case 0:
        talk(120);
        break;
    case 1:
        talk(121);
        break;
    case 2:
        talk(122);
        break;
    case 3:
        talk(123);
        break;
    }
    if (g_state == 9) {
        g_state = 10;
        return;
    }
    menu_text_window();
    g_menu_buttons_on = 0;
    g_cd_mode = 1;
    menu_draw();
    switch (a1) {
    case 0:
        for (p = 130; p <= 138; p++) {
            talk(p);
        }
        break;
    case 1:
        for (p = 139; p <= 151; p++) {
            talk(p);
        }
        break;
    case 2:
        for (p = 152; p <= 160; p++) {
            talk(p);
        }
        break;
    case 3:
        for (p = 161; p <= 172; p++) {
            talk(p);
        }
        break;
    }
    menu_text_window();
    g_cd_mode = 0;
    g_menu_buttons_on = 1;
    g_state = 10;
}

// FUNCTION 0x40CF3F
int slides_begin(void)
{
    fade_out(1);
    screen_clear();
    screen_show();
    menu_data_free();
    pic_free(0);
}

// FUNCTION 0x40CF6D
int slides_end(void)
{
    menu_data_load();
    fade_out(0);
    menu_draw();
    fade_in(1);
}

// FUNCTION 0x40CF96
int work_picture(int a1)
{
    int p[13];

    if (g_state == 9) {
        return;
    }
    str_printf((int)p, "old%03d.grp", a1);
    pic_load("saorin04.pak", (int)p, 0);
    g_pic_show = 1;
    g_pic_opaque = 1;
    g_pic_x = 104;
    g_pic_y = 24;
}

// FUNCTION 0x40D006
int slide_show(int a1)
{
    int p[13];
    int a;
    int b;
    unsigned char c;

    if (g_state == 9) {
        return;
    }
    str_printf((int)p, "old%03d.grp", a1);
    pic_load("saorin04.pak", (int)p, 0);
    g_pic_show = 1;
    g_pic_opaque = 1;
    g_pic_x = 0;
    g_pic_y = 40;
    fade_out(0);
    pic_draw_all();
    screen_flip_rows();
    screen_show();
    fade_in(1);
    input_reset(0);
    while (1) {
        if (g_state == 9) {
            break;
        }
        input_get((int)&b, (int)&a, (int)&c);
        if (c & 32) {
            break;
        }
        if (c & 16) {
            g_state = 9;
        }
    }
    pic_free(0);
    fade_out(1);
    screen_clear();
    screen_show();
}
