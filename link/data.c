/* The data of SAORIN.EXE, in the order of the exe. tools/build.py puts each where its GLOBAL line says; the
 * strings written inside functions come from match/. A PIECE is what one source file of the makers brought along:
 * the linker left room behind each (a fifth of its size), so their places follow from their sizes.
 * Names: g_... as in match/ (g_ and an address: nothing better known), t_...: only another table refers to it.
 * The types are guesses from the contents: match/ declares most of them as int and casts. */


extern unsigned char t_44197C[];
extern int t_454A70[];
extern int g_lzs_ring[];
extern int g_wave_out;
extern int g_cd_track;
extern int g_cd_pos[];
extern int g_wave_mem;
extern int g_wave_data;
extern int g_wave_hdr_data;
extern int g_wave_hdr_size;
extern int g_wave_hdr_recorded;
extern int g_wave_hdr_user;
extern int g_wave_hdr_flags;
extern int g_wave_hdr_loops;
extern int g_wave_hdr_next;
extern int g_wave_hdr_reserved[];
extern int g_cd_on;
extern int g_cd_dev;
extern int g_wave_on[];
extern int g_wave_now;
extern char g_wave_now_data[];
extern int g_font_list;
extern char g_font_count[];
extern int g_card_first;
extern int g_walk_cel[];
extern int g_walk3_cel;
extern int g_walk_wait[];
extern int g_walk3_wait;
extern int g_title_menu_on[];
extern int g_walk_step[];
extern int g_walk3_step;
extern int g_walk_x[];
extern int g_walk3_x;
extern int g_walk_y[];
extern int g_walk3_y;
extern int g_title_mesh;
extern int g_title_start_on[];
extern int g_visited_news;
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
extern int g_visited_vote[];
extern int g_cursor;
extern int g_cursor_talk;
extern int g_cursor_news;
extern int g_cursor_scenario;
extern int g_cursor_game;
extern int g_cursor_corner;
extern int g_cursor_works;
extern int g_cursor_vote;
extern int g_cursor_sub;
extern int g_cursor_song[];
extern int g_rnd_min;
extern int g_rnd;
extern int g_rnd_msec;
extern int g_rnd_hour;
extern int g_rnd_sec;
extern int g_scroll_right;
extern int g_scroll_top;
extern int g_scroll_bottom;
extern int g_scroll_left[];
extern int g_printf_digit[];
extern int g_printf_args;
extern int g_printf_out;
extern int g_printf_in;
extern int g_talk_pos;
extern char g_talk_now[];
extern int g_card_talk_now;
extern char g_card_talk_pos[];
extern char g_keys;
extern char g_key_lbutton;
extern char g_key_rbutton[];
extern char g_key_back[];
extern char g_key_return[];
extern char g_key_space[];
extern char g_key_left;
extern char g_key_up;
extern char g_key_right;
extern int g_key_down[];
extern short g_key_x;
extern char g_key_z[];
extern short g_key_pad2;
extern short g_key_pad4;
extern short g_key_pad6;
extern int g_key_pad8[];
extern int g_text_x;
extern int g_text_y;
extern int g_glyph_bits[];
extern int g_glyph[];
extern int g_glyph_w;
extern int g_glyph_h[];
extern char g_text_left[];
extern int g_face_time;
extern int g_face_talking;
extern int g_face_blinking;
extern int g_face_mouth_step;
extern int g_face_type;
extern int g_face_eye_step;
extern int g_card_face_time;
extern int g_card_face_talking;
extern int g_card_face_blinking;
extern int g_card_mouth_step;
extern int g_card_face_type;
extern int g_card_eye_step;
extern int g_dib[];
extern int g_dib_rgb[];
extern int g_dib_buf[];
extern int g_dib_rgb_buf[];
extern int g_timer2[];
extern int g_timer1;
extern int g_hwnd[];
extern int g_cd_mode;
extern int g_clear_color;
extern int g_frame_on;
extern int g_race_cip_mem;
extern int g_menu_back_mem;
extern int g_menu_back_map;
extern int g_goal_count;
extern int g_menu_cursor;
extern int g_pal_sem[];
extern int g_vote_now;
extern int g_vote_now_1;
extern int g_vote_now_2;
extern int g_vote_now_3;
extern int g_race_cip;
extern int g_area_on[];
extern int g_menu_cip_mem;
extern int g_view_end;
extern int g_lup_y;
extern int g_lup_x;
extern int g_card_cursor_type[];
extern int g_menu_spr[];
extern int g_ok_pressed;
extern int g_card_review;
extern int g_scene_level;
extern int g_rdown_y;
extern int g_rdown_x;
extern int g_text_skip[];
extern int g_card_pokes;
extern int g_money;
extern int g_key_sem;
extern int g_race_back_cip;
extern int g_card_cpu_knew[];
extern char g_pal;
extern char g_pal_g;
extern char g_pal_b;
extern char g_pal_flags[];
extern char g_pal_245;
extern char g_pal_245_g;
extern char g_pal_245_b[];
extern int g_other_window[];
extern int g_lbutton;
extern int g_race_spr;
extern int g_card_result_mesh;
extern int g_text_time;
extern int g_race_spr_mem;
extern int g_button_count[];
extern int g_vote_done;
extern int g_vote_done_1;
extern int g_vote_done_2;
extern int g_vote_done_3;
extern int g_text_dc;
extern int g_screen_mem;
extern int g_text_shadow;
extern int g_bet_cursor;
extern int g_card_stage_mesh;
extern int g_vote_page;
extern int g_wave_busy[];
extern int g_manual_cip[];
extern int g_manual_back_map;
extern int g_client_w;
extern int g_client_h;
extern int g_card_pick1;
extern int g_card_pick2;
extern int g_redraw;
extern int g_card_spr;
extern int g_card_point_rule[];
extern int g_msg[];
extern int g_card_stage[];
extern int g_card_result;
extern int g_mouse_y;
extern int g_mouse_x;
extern int g_frame_h;
extern int g_frame_w;
extern int g_thread;
extern int g_card_no;
extern int g_card_open;
extern int g_card_taken;
extern int g_card_known;
extern int g_card_memory[];
extern int g_menubar_h;
extern int g_screen[];
extern int g_card_cip_mem;
extern int g_card_cip[];
extern int g_race_se_move;
extern int g_race_se_coin;
extern int g_race_se_start;
extern int g_race_se_count;
extern int g_race_se_go[];
extern int g_card_stage_on;
extern int g_menu_spr_mem;
extern int g_race_back_cip_mem;
extern int g_ldown_y;
extern int g_instance;
extern int g_ldown_x;
extern int g_goal_order;
extern int g_goal_second[];
extern int g_menu_cip;
extern int g_race_review;
extern int g_card_back_cip;
extern int g_vote_rank;
extern int g_vote_rank_1;
extern int g_vote_rank_2;
extern int g_vote_rank_3;
extern int g_ex;
extern int g_ex_spr;
extern int g_ex_cip_mem;
extern int g_ex_cip[];
extern int g_find_proc;
extern int g_unused_45ab64;
extern int g_card_cursor_on;
extern int g_text_nowait;
extern int g_manual_cip_mem;
extern int g_state;
extern int g_scene_dark;
extern int g_rbutton;
extern int g_other_found[];
extern int g_card_combo;
extern int g_card_combo_cpu;
extern int g_card_back_mem;
extern int g_cancel_pressed;
extern int g_menu_color;
extern int g_card_wins;
extern int g_screen_copy;
extern int g_font_size;
extern int g_screen_w;
extern int g_card_back_cip_mem;
extern int g_text_color;
extern int g_text_key_wait;
extern int g_window_on;
extern int g_menu_buttons_on;
extern int g_view_buttons_on;
extern int g_screen_h;
extern int g_bet_cursor_on[];
extern int g_area_up_left;
extern int g_area_up_top;
extern int g_area_up_right;
extern int g_area_up_bottom;
extern int g_area_down_left;
extern int g_area_down_top;
extern int g_area_down_right;
extern int g_area_down_bottom;
extern int g_area_left_left;
extern int g_area_left_top;
extern int g_area_left_right;
extern int g_area_left_bottom;
extern int g_area_right_left;
extern int g_area_right_top;
extern int g_area_right_right;
extern int g_area_right_bottom;
extern int g_area_upleft_left;
extern int g_area_upleft_top;
extern int g_area_upleft_right;
extern int g_area_upleft_bottom;
extern int g_area_upright_left;
extern int g_area_upright_top;
extern int g_area_upright_right;
extern int g_area_upright_bottom;
extern int g_area_downleft_left;
extern int g_area_downleft_top;
extern int g_area_downleft_right;
extern int g_area_downleft_bottom;
extern int g_area_downright_left;
extern int g_area_downright_top;
extern int g_area_downright_right;
extern int g_area_downright_bottom;
extern int g_menu_se_move;
extern int g_menu_se_ok;
extern int g_menu_se_cancel[];
extern int g_race_back_mem;
extern int g_wave_sem;
extern int g_window_big;
extern int g_screen_lit;
extern int g_caption_h;
extern int g_rup_y;
extern int g_no_flip;
extern int g_rup_x;
extern int g_card_spr_mem;
extern int g_race_back_map;
extern int g_screen_copy_mem;
extern int g_card_cursor;
extern int g_card_back_map;
extern int g_race_result_on;
extern int g_runner[];
extern int g_runner_state[];
extern int g_runner0_power[];
extern int g_runner1_power[];
extern int g_runner2_power[];
extern int g_runner3_power[];
extern int g_runner4_power[];
extern int g_card_points;
extern int g_card_points_cpu;
extern int g_text_delay[];
extern int g_card_se_move;
extern int g_card_se_pick;
extern int g_card_se_open;
extern int g_card_se_hit[];
extern int g_desktop_h[];
extern int g_odds;
extern int g_bets[];
extern int g_odds_5;
extern int g_bets_5[];
extern int g_desktop_w[];
extern char g_pal_org;
extern char g_pal_org_g;
extern char g_pal_org_b;
extern char g_pal_org_flags[];
extern char g_pal_org_245;
extern char g_pal_org_245_g;
extern char g_pal_org_245_b[];
extern int g_manual_back_mem;
extern int g_top_page;
extern int g_card_pairs;
extern int g_card_pairs_cpu;
extern int g_menu_back_cip_mem;
extern int g_fading;
extern int g_menu_back_cip;
extern int g_card_cpu_first;
extern int g_view_cursor;
extern int g_text_end[];
extern int g_chip_mask[];
extern int g_chip[];
extern int g_chip_tmp[];
extern int g_sys_color_no[];
extern char g_pal_fade;
extern char g_pal_fade_g;
extern char g_pal_fade_b;
extern char g_pal_fade_flags[];
extern char g_sys_color[];
extern char g_pal_mask_1;
extern int g_pal_mask[];
extern int g_pal_saved[];
extern int g_hpal[];
extern int g_pic_opaque;
extern int g_pic_show;
extern int g_pic_x;
extern int g_pic_y;
extern int g_pic_mem;
extern int g_pic_data;
extern int g_pic_color;
extern int g_pic_mesh;
extern int g_pic_mesh_color[];
extern int g_layer_show;
extern int g_layer_x;
extern int g_layer_y;
extern int g_layer_w;
extern int g_layer_h;
extern int g_layer_mem;
extern int g_layer_data;
extern int g_layer1_show[];
extern int g_layer17_show[];
extern int g_layer18_show[];
extern int g_layer21_show[];
extern int g_layer22_show[];
extern int g_layer26_show;
extern int g_layer26_x;
extern int g_layer26_y[];
extern int g_layer26_data[];

/* ---- file ---- */
// PIECE 0x439A30

/* ---- song ---- */
// PIECE 0x439B48

// GLOBAL 0x439B48
char *g_song_text[162] = {
    "{sc17b16f32（あぁ）抱きしめていたい}",
    "{c20b21f32s（あぁ）ew4300t400抱きしめていたい}",
    "{sc17b16f32（あぁ）ふたりの体を}",
    "{c20b21f32s（あぁ）ew4300t400ふたりのt1200体t400を}",
    "{sc17b16f32あなたのその腕その胸の中でわたしを}",
    "{c20b21f32w600t400あなたのそのt800腕t400そのt800胸t400のt800中t400でt2600わt400たt200しを}",
    "{sc17b16f32わたしのこの腕この胸の中であなたを}",
    "{c20b21f32w600t400わたしのこのt800腕t400このt800胸t400のt800中t400でt2600あt400なt200たを}",
    "{sc17b16f32あなたの瞳と温もりの中でわたしを}",
    "{c20b21f32w600t400あなたのt1200瞳t400とt800温t400もりのt800中t400でt2600わt400たt200しを}",
    "{sc17b16f32わたしの瞳と温もりの中であなたを}",
    "{c20b21f32w600t400わたしのt1200瞳t400とt800温t400もりのt800中t400でt2600あt400なt200たを}",
    "{sc17b16f32（あぁ）暖めあいたい}",
    "{c20b21f32s（あぁ）ew4300t1200暖t400めあいたい}",
    "{sc17b16f32（あぁ）ふたりの心を}",
    "{c20b21f32s（あぁ）ew4300t400ふたりのt1200心を}",
    "{sc17b16f32あなたの笑顔と優しさの中でわたしを}",
    "{c20b21f32w600t400あなたの笑t800顔t400とt800優t400しさのt800中t400でt2600わt400たt200しを}",
    "{sc17b16f32わたしの笑顔と優しさの中であなたを}",
    "{c20b21f32w600t400わたしの笑t800顔t400とt800優t400しさのt800中t400でt2600あt400なt200たを}",
    "{sc17b16f32あなたの涙と唇の中でわたしを}",
    "{c20b21f32w600t400あなたのt1200涙t400とt1600唇t400のt800中t400でt2600わt400たt200しを}",
    "{sc17b16f32わたしの涙と唇の中であなたを}",
    "{c20b21f32w600t400わたしのt1200涙t400とt1600唇t400のt800中t400でt2600あt400なt200たを}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{sc17b16f32月の光に　ひとり身をさらしては}",
    "{c20b21f32w600t740月t1110のt1850光t1480にt740　t370ひとt1110りt370身をさらしt740ては}",
    "{sc17b16f32遠い昔の思い　心にうつされて}",
    "{c20b21f32w600t740遠t1110いt1850昔t740のt740思t740いt370　t1110心t370にうt740つt370されて}",
    "{sc17b16f32月にうつるは　私　あなたの胸に}",
    "{c20b21f32w740t740月t1110にt370うt740つるt1480はt740　t1110私t740　t370あなたのt1110胸t370に}",
    "{sc17b16f32抱かれ　最期に　とわの絆むすぶ}",
    "{c20b21f32t370w740t370抱かt740れt370　t1110最t740期t370に　とわt1110の絆t370むすぶ}",
    "{sc17b16f32とわに愛しあって}",
    "{c20b21f32t1480とわt2960にt2590愛t370しあって}",
    "{sc17b16f32未来で出会いたい}",
    "{c20b21f32t1480未t1480来t2960でt1110出t370会t1110いt370たい}",
    "{sc17b16f32あなたの胸に　抱かれ安らぎをえる}",
    "{c20b21f32w740t370あなt1110たt370のt1480胸t1480にt740　t370抱かt1110れt740安t370らぎをt740える}",
    "{sc17b16f32私　夢見て　信じたいと思っていた}",
    "{c20b21f32w600t1110私t740　t1110夢t740見t370て　t740信t1110じt370たいとt1110思t370っていた}",
    "{sc17b16f32あなた囁き　絆確かめあうの}",
    "{c20b21f32w740t370あなt1110たt1850囁t1480きt740　t1850絆t740確t370かめあt740うの}",
    "{sc17b16f32心　開いて　真実に目を向け}",
    "{c20b21f32w640t1110心t740　t1110開t740いt370て　t740真t1110実t370にt740目t370を向け}",
    "{sc17b16f32あなた　巡り会えて}",
    "{c20b21f32t1480あなt2590たt370　t2590巡t370り会えて}",
    "{sc17b16f32もう二度と失わない}",
    "{c20b21f32t1110もt370うt740二度t2590とt1850失t1110わt370ない}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{sc17b16f32私　貴方　見つめても}",
    "{c20b21f32w740t2220私t740　t1480貴t740方t1480　t740見つめt1480てt740も}",
    "{sc17b16f32貴方　私　気づかない}",
    "{c20b21f32t1480貴t740方　t2220私t1480　t740気づかt1480なt740い}",
    "{sc17b16f32私が　貴方を　思うと}",
    "{c20b21f32t1480私t740が　t1110貴t370方t1110をt1480　t1480思t740うと}",
    "{sc17b16f32心が　切なく　締め付ける}",
    "{c20b21f32t1480心t740が　t1110切t370なt1110くt1480　t740締め付t2960けt370る}",
    "{sc17b16f32私の　思い　とどいてね}",
    "{c20b21f32t1850私t740の　t1480思t1480いt740　t740とどいt1480てt370ね}",
    "{sc17b16f32心の　中は　貴方だけ}",
    "{c20b21f32t1850心t740の　t1480中t1480はt740　t1480貴t740方t1480だt370け}",
    "{sc17b16f32貴方は　何を　思うの}",
    "{c20b21f32t1110貴t370方t740は　t1480何t1110をt1480　思t740うの}",
    "{sc17b16f32私の　事で　満ちていって}",
    "{c20b21f32t1480私t740の　t1480事t1110でt1480　t740満ちてt2590いt370って}",
    "{sc17b16f32遠い　記憶の　結ぶのは}",
    "{c20b21f32t1480遠t740いt370　t370記t1480憶のt740　t1480結t740ぶt1480のt370は}",
    "{sc17b16f32いつの　事か　寂しい}",
    "{c20b21f32t740いつt740の　t1480事かt740　t2220寂t1480しt370い}",
    "{sc17b16f32気付いて　下さい　私を}",
    "{c20b21f32t370気t740付t370いt740て　t1110下t370さt1110いt1480　t2220私t370を}",
    "{sc17b16f32貴方と　早く　供にいたい}",
    "{c20b21f32t1110貴t370方t1110とt740　t1110早くt1480　供t370にいt2960たt370い}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{sc17b16f32いつも　隣で笑ってくれた}",
    "{c20b21f32w1350t180いt360つt1000もt260　t900隣t1800でt360笑t180っt540てくt900れt50た}",
    "{sc17b16f32貴方に　恋していたの}",
    "{c20b21f32w1125t540貴t360方t1000にt620　t540恋t720しt540ていt360たt50の}",
    "{sc17b16f32だけど　私は１５歳}",
    "{c20b21f32t180だt360けt2000どt880　t1440私t180はt1080１t540５t50歳}",
    "{sc17b16f32子供は貴方の趣味じゃないかな？}",
    "{c20b21f32t180子t540供t360はt540貴t180方t360のt180趣t360味t1080sじeゃt540なt180いt360かt50sなe？}",
    "{sc17b16f32でもね　いつだって側にいてほしい}",
    "{c20b21f32w90t90でもt1000ねt620　t360いt1080つt180だt360っt540てt1260側t540にt360いt540てt90ほt90しい}",
    "{sc17b16f32私の胸の苦しさ知って！}",
    "{c20b21f32w500t1080私t360のt900胸t1080のt1260苦t900しt900さt900知t360っt100sてe！}",
    "{sc17b16f32私と一緒に　並んで歩く}",
    "{c20b21f32w1080t900私t1260とt540一t360緒t1000にt800　t360並t180んt540でt1440歩t50く}",
    "{sc17b16f32貴方は　お兄ちゃんのよう}",
    "{c20b21f32w1125t540貴t360方t1000はt620　t180おt1080兄t540sちeゃんt360のt80sよeう}",
    "{sc17b16f32背丈　全然不釣り合い}",
    "{c20b21f32t540背t2000丈t880　t900全t720然t540不t540釣りt360合t50い}",
    "{sc17b16f32私は貴方の兄妹じゃない}",
    "{c20b21f32t720私t360はt540貴t180方t360のt1080兄t1080妹t180sじeゃt360なt50い}",
    "{sc17b16f32あのね　約束を覚えてるかな？}",
    "{c20b21f32w90t90あのt1000ねt620　t1440約t540束をt1800覚t360えt540てt90るかsなe？}",
    "{sc17b16f32私をいつも守ってお願い！}",
    "{c20b21f32w500t1080私t360をt540いt360つt1080もt1800守t360っt540ておt720願t100sいe！}",
    "{sc17b16f32秋の　夜空に花火の光}",
    "{c20b21f32w1350t540秋t1000のt260　t360夜t540空t1800にt540花火の光}",
    "{sc17b16f32二人だけ花火大会}",
    "{c20b21f32w1080t360二t180人t360だt1620けt540花t720火t1080大t100会}",
    "{sc17b16f32最後　残った線香花火}",
    "{c20b21f32t540最t2000後t880　t900残t540っt180たt540線香t900花t100火}",
    "{sc17b16f32切ない吐息まぶしい光}",
    "{c20b21f32t540切t180なt360いt180吐t540息t360まt180ぶt540しt1710いt100光}",
    "{sc17b16f32あの日　確かめた肌の温もり}",
    "{c20b21f32w90t90あのt1000日t620　t1440確t180かt360めt540たt1260肌t540のt900温t90もり}",
    "{sc17b16f32貴方ついていく一生　私}",
    "{c20b21f32w500t720貴t360方t540つt360いt1080てt720いt540くt900一t1000生t260　t100私}",
    "{sc17b16f32子供のような　私が嫌い}",
    "{c20b21f32w1080t270子t540供t1260のt720よt180うt1000なt800　t1080私t540がt900嫌t100い}",
    "{sc17b16f32恐がりで泣き虫なのよ}",
    "{c20b21f32w945t360恐t180がt360りt1800でt180泣t360きt1260虫t540なt360のt100よ}",
    "{sc17b16f32貴方　意地悪でも優しい}",
    "{c20b21f32t540貴t2000方t880　t540意t360地t720悪t540でもt900優t100sしeい}",
    "{sc17b16f32貴方の背中安らぎの場所}",
    "{c20b21f32t540貴t180方t360のt180背t540中t540安t540らt1350ぎt360の場t100所}",
    "{sc17b16f32思いがけないの愛の告白}",
    "{c20b21f32w90t180思t1620いt360がt1080けt180なt360いt540のt1260愛t900のt540告t100白}",
    "{sc17b16f32背中で泣いていいよね　私}",
    "{c20b21f32w500t360背t720中t360でt180泣t360いt1260てt540いいt900よt1000ねt260　t100私}",
    "{sc17b16f32あのね　いつだって側にいてほしい}",
    "{c20b21f32w90t90あのt1000ねt620　t360いt1080つt180だt360っt540てt1260側t540にt360いt540てt90ほt90しい}",
    "{sc17b16f32貴方ついていく一生　私}",
    "{c20b21f32w500t720貴t360方t540つt360いt1080てt720いt540くt900一t1000生t260　t100私}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{sc17b16f60夜の風}",
    "{sc17b16f60ためいき}",
    "{sc17b16f60初音}",
    "{sc17b16f60かえでの思い}",
    "{sc17b16f32作詩　神奈月☆神楽r作曲　高橋　龍也}",
    "{sc17b16f32作詩　山田　雅章r作曲　中上　和英}",
    "{sc17b16f32作詩　山田　雅章r作曲　下川　直哉}",
    "{sc17b16f32作詩　ＰＡＣＯr作曲　下川　直哉}",
    "{sc17b16f32ロケ地　水門}",
    "{sc17b16f32ロケ地　柏木家}",
    "{sc17b16f32ロケ地　公園}",
    "{sc17b16f32楓のおもひで}"
};

/* ---- race_data ---- */
// PIECE 0x43C378

/* ---- sound ---- */
// PIECE 0x43C4C0

// GLOBAL 0x43C4C0
int g_lzs_bit[10] = {
    1, 2, 4, 8, 16, 32, 64, 128, 0, 0
};

// GLOBAL 0x43C4E8
int g_cd_playing = 0;

// GLOBAL 0x43C4EC
int g_wave_playing = 0;

// GLOBAL 0x43C4F0
int g_wave_priority = 0;

/* ---- font ---- */
// PIECE 0x43C5B8

// GLOBAL 0x43C5B8
int g_font_selected = 0;

// GLOBAL 0x43C5BC
int g_font_old = 0;

// GLOBAL 0x43C5C0
char g_font_name[32] = "ＦＡ ぽぽる";

// GLOBAL 0x43C5E0
int g_font_changed = 0;

/* ---- pic ---- */
// PIECE 0x43C6B8

/* ---- card_main ---- */
// PIECE 0x43C6C8

// GLOBAL 0x43C6C8
int g_card_bonus1_seen = 0;

// GLOBAL 0x43C6CC
int g_card_bonus2_seen[2] = {
    0, 0
};

/* ---- title_logo ---- */
// PIECE 0x43C888

// GLOBAL 0x43C888
int g_title_back_x = 0;

// GLOBAL 0x43C88C
int g_title_back_y = 32;

// GLOBAL 0x43C890
int g_walk0_right[6] = {
    1, 1, 2, 3, 3, 2
};

// GLOBAL 0x43C8A8
int g_walk0_left[6] = {
    4, 4, 5, 6, 6, 5
};

// GLOBAL 0x43C8C0
int g_walk1_right[10] = {
    7, 7, 7, 8, 8, 9, 9, 9, 8, 8
};

// GLOBAL 0x43C8E8
int g_walk1_left[10] = {
    10, 10, 10, 11, 11, 12, 12, 12, 11, 11
};

// GLOBAL 0x43C910
int g_walk2_right[12] = {
    13, 13, 13, 14, 14, 14, 15, 15, 15, 16, 16, 16
};

// GLOBAL 0x43C940
int g_walk2_left[12] = {
    16, 16, 16, 15, 15, 15, 14, 14, 14, 13, 13, 13
};

// GLOBAL 0x43C970
int g_walk3_right[10] = {
    17, 17, 17, 18, 18, 19, 19, 19, 18, 18
};

// GLOBAL 0x43C998
int g_walk3_left[10] = {
    20, 20, 20, 21, 21, 22, 22, 22, 21, 21
};

// GLOBAL 0x43C9C0
int g_walk_dir[3] = {
    0, 0, 0
};

// GLOBAL 0x43C9CC
int g_walk3_dir = 0;

/* ---- menu_main ---- */
// PIECE 0x43CAD8

// GLOBAL 0x43CAD8
int g_shizuku_votes = 90;

// GLOBAL 0x43CADC
int g_shizuku_votes_1 = 205;

// GLOBAL 0x43CAE0
int g_shizuku_votes_2[2] = {
    20, 0
};

// GLOBAL 0x43CAE8
int g_kizuato_votes = 225;

// GLOBAL 0x43CAEC
int g_kizuato_votes_1 = 140;

// GLOBAL 0x43CAF0
int g_kizuato_votes_2 = 165;

// GLOBAL 0x43CAF4
int g_kizuato_votes_3 = 150;

/* ---- race_text ---- */
// PIECE 0x43CD40

// GLOBAL 0x43CD40
int g_race_text_layer[6] = {
    0, 1, 2, 3, 4, 5
};

// GLOBAL 0x43CD58
int g_race_text_w[6] = {
    32, 32, 32, 32, 160, 10
};

// GLOBAL 0x43CD70
int g_race_text_h[6] = {
    112, 112, 112, 112, 30, 10
};

// GLOBAL 0x43CD88
int g_race_text_x[6] = {
    363, 555, 400, 592, 48, 0
};

// GLOBAL 0x43CDA0
int g_race_text_y[6] = {
    351, 351, 351, 351, 394, 0
};

// GLOBAL 0x43CDB8
int g_race_text_row[5] = {
    0, 24, 48, 72, 96
};

/* ---- card_play ---- */
// PIECE 0x43CE00

// GLOBAL 0x43CE00
int g_card_remember_rate[8] = {
    98, 95, 90, 85, 80, 75, 70, 0
};

// GLOBAL 0x43CE20
int g_card_keep_rate[8] = {
    98, 95, 90, 85, 80, 75, 70, 0
};

// GLOBAL 0x43CE40
unsigned char g_card_sure_rate[27] = {
    100, 0, 0, 0, 100, 0, 0, 0, 95, 0, 0, 0, 90, 0, 0, 0, 85, 0, 0, 0,
    80, 0, 0, 0, 80, 0, 0
};

/* ---- command ---- */
// PIECE 0x43CE70

/* ---- view_select ---- */
// PIECE 0x43CF08

// GLOBAL 0x43CF08
int g_view_left[4] = {
    33, 135, 237, 237
};

// GLOBAL 0x43CF18
int g_view_top[4] = {
    311, 311, 311, 381
};

// GLOBAL 0x43CF28
int g_view_right[4] = {
    123, 225, 327, 327
};

// GLOBAL 0x43CF38
unsigned char g_view_bottom[17] = {
    95, 1, 0, 0, 95, 1, 0, 0, 95, 1, 0, 0, 165, 1, 0, 0, 0
};

/* ---- palette ---- */
// PIECE 0x43CF58

// GLOBAL 0x43CF58
unsigned char g_sys_pal_low[1] = {
    0
};

// GLOBAL 0x43CF59
unsigned char g_sys_pal_low_g[1] = {
    0
};

// GLOBAL 0x43CF5A
unsigned char g_sys_pal_low_b[25] = {
    0, 255, 150, 150, 255, 0, 0, 100, 0, 0, 100, 100, 255, 0, 0, 255, 0, 0, 100, 30,
    30, 50, 80, 80, 110
};

// GLOBAL 0x43CF73
unsigned char g_sys_pal_high[1] = {
    30
};

// GLOBAL 0x43CF74
unsigned char g_sys_pal_high_g[1] = {
    30
};

// GLOBAL 0x43CF75
unsigned char g_sys_pal_high_b[25] = {
    30, 255, 255, 0, 0, 100, 200, 200, 200, 0, 0, 200, 200, 200, 200, 0, 50, 100, 150, 50,
    50, 200, 255, 255, 255
};

/* ---- menu_draw ---- */
// PIECE 0x43CF98

// GLOBAL 0x43CF98
int g_menu_back_x = 0;

// GLOBAL 0x43CF9C
int g_menu_back_y = 640;

// GLOBAL 0x43CFA0
int g_button_x[8] = {
    16, 192, 16, 192, 16, 192, 16, 192
};

// GLOBAL 0x43CFC0
int g_button_y[8] = {
    16, 16, 80, 80, 144, 144, 208, 208
};

// GLOBAL 0x43CFE0
int g_vote_x[4] = {
    16, 96, 176, 256
};

// GLOBAL 0x43CFF0
int g_vote_y[4] = {
    160, 160, 160, 160
};

// GLOBAL 0x43D000
int g_view_button_x[4] = {
    33, 135, 237, 237
};

// GLOBAL 0x43D010
int g_view_button_y[4] = {
    311, 311, 311, 381
};

// GLOBAL 0x43D020
int g_cd_button_x[6] = {
    33, 135, 237, 33, 237, 0
};

// GLOBAL 0x43D038
unsigned char g_cd_button_y[18] = {
    99, 1, 0, 0, 99, 1, 0, 0, 99, 1, 0, 0, 145, 1, 0, 0, 145, 1
};

/* ---- chip ---- */
// PIECE 0x43D070

// GLOBAL 0x43D070
int g_chip_quarter[4] = {
    0, 512, 16, 528
};

// GLOBAL 0x43D080
unsigned char g_digit[440] = {
    8, 8, 8, 8, 8, 8, 8, 8, 8, 0, 0, 8, 8, 0, 0, 8, 8, 0, 0, 8,
    8, 0, 0, 8, 8, 0, 0, 8, 8, 0, 0, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    0, 8, 8, 0, 0, 8, 8, 0, 0, 0, 8, 0, 0, 0, 8, 0, 0, 0, 8, 0,
    0, 0, 8, 0, 0, 0, 8, 0, 0, 0, 8, 0, 0, 0, 8, 0, 0, 0, 8, 0,
    8, 8, 8, 8, 8, 8, 8, 8, 0, 0, 0, 8, 0, 0, 0, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 0, 0, 0, 8, 0, 0, 0, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 0, 0, 0, 8, 0, 0, 0, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 0, 0, 0, 8, 0, 0, 0, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 0, 0, 8, 8, 0, 0, 8, 8, 0, 0, 8, 8, 0, 0, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 0, 0, 0, 8, 0, 0, 0, 8, 0, 0, 0, 8, 0, 0, 0, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 0, 0, 0, 8, 0, 0, 0, 8, 8, 8, 8,
    8, 8, 8, 8, 0, 0, 0, 8, 0, 0, 0, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 0, 0, 0, 8, 0, 0, 0, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 0, 0, 8, 8, 0, 0, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 0, 0, 0, 8, 0, 0, 0, 8, 0, 0, 0, 8,
    0, 0, 0, 8, 0, 0, 0, 8, 0, 0, 0, 8, 0, 0, 0, 8, 0, 0, 0, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 0, 0, 8, 8, 0, 0, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 0, 0, 8, 8, 0, 0, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 0, 0, 8, 8, 0, 0, 8, 8, 0, 0, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 0, 0, 0, 8, 0, 0, 0, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 8, 8, 8,
    8, 8, 8, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

// GLOBAL 0x43D238
int g_digit_pos[3] = {
    49, 54, 59
};

/* ---- card_draw ---- */
// PIECE 0x43D2B0

// GLOBAL 0x43D2B0
int g_card_x[24] = {
    8, 80, 152, 224, 296, 368, 8, 80, 152, 224, 296, 368, 8, 80, 152, 224,
    296, 368, 8, 80, 152, 224, 296, 368
};

// GLOBAL 0x43D310
int g_card_y[24] = {
    128, 128, 128, 128, 128, 128, 216, 216, 216, 216, 216, 216, 304, 304, 304, 304,
    304, 304, 392, 392, 392, 392, 392, 392
};

// GLOBAL 0x43D370
int g_card_cursor_cel[2] = {
    26, 27
};

// GLOBAL 0x43D378
int g_card_cursor_x[26] = {
    24, 96, 168, 240, 312, 384, 24, 96, 168, 240, 312, 384, 24, 96, 168, 240,
    312, 384, 24, 96, 168, 240, 312, 384, 520, 0
};

// GLOBAL 0x43D3E0
unsigned char g_card_cursor_y[101] = {
    150, 0, 0, 0, 150, 0, 0, 0, 150, 0, 0, 0, 150, 0, 0, 0, 150, 0, 0, 0,
    150, 0, 0, 0, 238, 0, 0, 0, 238, 0, 0, 0, 238, 0, 0, 0, 238, 0, 0, 0,
    238, 0, 0, 0, 238, 0, 0, 0, 70, 1, 0, 0, 70, 1, 0, 0, 70, 1, 0, 0,
    70, 1, 0, 0, 70, 1, 0, 0, 70, 1, 0, 0, 158, 1, 0, 0, 158, 1, 0, 0,
    158, 1, 0, 0, 158, 1, 0, 0, 158, 1, 0, 0, 158, 1, 0, 0, 150, 0, 0, 0,
    0
};

/* ---- misc ---- */
// PIECE 0x43D498

// GLOBAL 0x43D498
unsigned char g_sin[91] = {
    0, 4, 8, 13, 17, 22, 26, 31, 35, 39, 44, 48, 53, 57, 61, 65, 70, 74, 78, 83,
    87, 91, 95, 99, 103, 107, 111, 115, 119, 123, 127, 131, 135, 138, 142, 146, 149, 153, 156, 160,
    163, 167, 170, 173, 177, 180, 183, 186, 189, 192, 195, 198, 200, 203, 206, 208, 211, 213, 216, 218,
    220, 223, 225, 227, 229, 231, 232, 234, 236, 238, 239, 241, 242, 243, 245, 246, 247, 248, 249, 250,
    251, 251, 252, 253, 253, 254, 254, 254, 255, 255, 255
};

/* ---- menu_select ---- */
// PIECE 0x43D508

// GLOBAL 0x43D508
int g_button_left[8] = {
    16, 192, 16, 192, 16, 192, 16, 192
};

// GLOBAL 0x43D528
int g_button_top[8] = {
    16, 16, 80, 80, 144, 144, 208, 208
};

// GLOBAL 0x43D548
int g_button_right[8] = {
    172, 348, 172, 348, 172, 348, 172, 348
};

// GLOBAL 0x43D568
unsigned char g_button_bottom[35] = {
    55, 0, 0, 0, 55, 0, 0, 0, 119, 0, 0, 0, 119, 0, 0, 0, 183, 0, 0, 0,
    183, 0, 0, 0, 247, 0, 0, 0, 247, 0, 0, 0, 0, 0, 0
};

/* ---- leaf_logo ---- */
// PIECE 0x43D5A8

// GLOBAL 0x43D5A8
short g_leaf_step[1] = {
    0
};

// GLOBAL 0x43D5AA
short g_leaf_step_g[1] = {
    0
};

// GLOBAL 0x43D5AC
short g_leaf_step_b[16] = {
    -16, -16, 0, 16, 16, -16, 0, 0, 0, -16, -16, 0, 16, 0, 0, 0
};

/* ---- card_input ---- */
// PIECE 0x43D5F8

// GLOBAL 0x43D5F8
int g_card_left[26] = {
    8, 80, 152, 224, 296, 368, 8, 80, 152, 224, 296, 368, 8, 80, 152, 224,
    296, 368, 8, 80, 152, 224, 296, 368, 490, 0
};

// GLOBAL 0x43D660
int g_card_top[26] = {
    128, 128, 128, 128, 128, 128, 216, 216, 216, 216, 216, 216, 304, 304, 304, 304,
    304, 304, 392, 392, 392, 392, 392, 392, 130, 0
};

// GLOBAL 0x43D6C8
int g_card_right[26] = {
    71, 143, 215, 287, 359, 431, 71, 143, 215, 287, 359, 431, 71, 143, 215, 287,
    359, 431, 71, 143, 215, 287, 359, 431, 590, 0
};

// GLOBAL 0x43D730
unsigned char g_card_bottom[99] = {
    207, 0, 0, 0, 207, 0, 0, 0, 207, 0, 0, 0, 207, 0, 0, 0, 207, 0, 0, 0,
    207, 0, 0, 0, 39, 1, 0, 0, 39, 1, 0, 0, 39, 1, 0, 0, 39, 1, 0, 0,
    39, 1, 0, 0, 39, 1, 0, 0, 127, 1, 0, 0, 127, 1, 0, 0, 127, 1, 0, 0,
    127, 1, 0, 0, 127, 1, 0, 0, 127, 1, 0, 0, 215, 1, 0, 0, 215, 1, 0, 0,
    215, 1, 0, 0, 215, 1, 0, 0, 215, 1, 0, 0, 215, 1, 0, 0, 230, 0, 0
};

/* ---- race_main ---- */
// PIECE 0x43D7E8

// GLOBAL 0x43D7E8
int g_race_bonus_money[4] = {
    200, 500, 1000, 0
};

// GLOBAL 0x43D7F8
int g_race_bonus_seen[4] = {
    0, 0, 0, 0
};

// GLOBAL 0x43D808
int g_runner_y[6] = {
    93, 144, 195, 246, 297, 0
};

// GLOBAL 0x43D820
int g_odds_base[10] = {
    3, 4, 5, 5, 6, 6, 6, 10, 15, 25
};

// GLOBAL 0x43D848
int g_odds_range[10] = {
    3, 3, 3, 6, 8, 10, 12, 10, 15, 20
};

/* ---- winmain ---- */
// PIECE 0x43D958

// GLOBAL 0x43D958
unsigned char g_mesh[2432] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
    1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0,
    1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0,
    0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0,
    0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0,
    0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0,
    1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0,
    1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0,
    1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0,
    1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0,
    1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1,
    0, 0, 0, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0,
    0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 1, 0, 1, 0,
    1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 1,
    0, 0, 0, 1, 0, 0, 0, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0,
    1, 0, 1, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
    1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 1,
    0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 1, 0, 1, 0, 1, 0, 1, 0,
    1, 0, 1, 0, 1, 0, 1, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
    0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0,
    0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 1, 0, 1, 0,
    1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 1, 0, 0, 0, 1, 0, 0,
    0, 1, 0, 0, 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0,
    1, 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1,
    1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 1, 0, 1,
    0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 0, 1, 0, 1, 0, 1, 0,
    1, 0, 1, 0, 1, 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1,
    0, 1, 0, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0,
    0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 0, 1, 0,
    1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 1,
    0, 1, 0, 1, 0, 1, 0, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0,
    1, 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1,
    1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 1, 0, 1,
    0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 0, 1, 0, 1, 0, 1, 0,
    1, 0, 1, 0, 1, 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1,
    0, 1, 0, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0,
    0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 0,
    1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 0, 1, 0, 1, 0, 1, 0, 1,
    0, 1, 0, 1, 0, 1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1,
    1, 0, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1,
    1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 0, 1, 0, 1,
    0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 1,
    1, 0, 1, 1, 1, 0, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1,
    0, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0,
    0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 0, 1, 1,
    1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1,
    0, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0,
    1, 1, 1, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1,
    1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 0, 1, 0, 1,
    0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1,
    0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1,
    0, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1,
    0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1,
    0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1,
    0, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1,
    0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1,
    1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1,
    1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1,
    1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 0, 0, 0, 2, 0, 0, 0, 4, 0, 0, 0, 8, 0, 0, 0,
    16, 0, 0, 0, 32, 0, 0, 0, 64, 0, 0, 0, 128, 0, 0, 0, 0, 1, 0, 0,
    0, 2, 0, 0, 0, 4, 0, 0, 0, 8, 0, 0, 0, 16, 0, 0, 0, 32, 0, 0,
    0, 64, 0, 0, 0, 128, 0, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 4, 0,
    0, 0, 8, 0, 0, 0, 16, 0, 0, 0, 32, 0, 0, 0, 64, 0, 0, 0, 128, 0,
    0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 4, 0, 0, 0, 8, 0, 0, 0, 16,
    0, 0, 0, 32, 0, 0, 0, 64, 0, 0, 0, 128
};

// GLOBAL 0x43E2D8
int g_bet_x[12] = {
    256, 256, 256, 256, 256, 448, 448, 448, 448, 448, 36, 0
};

// GLOBAL 0x43E308
int g_bet_y[12] = {
    351, 375, 399, 423, 447, 351, 375, 399, 423, 447, 439, 0
};

// GLOBAL 0x43E338
int g_bet_of_pair[25] = {
    0, 0, 1, 2, 3, 0, 0, 4, 5, 6, 1, 4, 0, 7, 8, 2,
    5, 7, 0, 9, 3, 6, 8, 9, 0
};

// GLOBAL 0x43E39C
char *g_app_title[1] = {
    "さおりんと一緒"
};

/* ---- menu_data ---- */
// PIECE 0x43E668

/* ---- time ---- */
// PIECE 0x43E9B0

// GLOBAL 0x43E9B0
char *g_day_name[7] = {
    "SUN",
    "MON",
    "TUE",
    "WEN",
    "THU",
    "FRI",
    "SAT"
};

// GLOBAL 0x43E9CC
char *g_month_name[13] = {
    0,
    "JAN",
    "FEB",
    "MAR",
    "APR",
    "MAY",
    "JUN",
    "JUL",
    "AUG",
    "SEP",
    "OCT",
    "NOV",
    "DEC"
};

// GLOBAL 0x43EA00
unsigned char g_hour_name[24] = {
    9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 0, 1, 2, 3, 4,
    5, 6, 7, 8
};

/* ---- gallery ---- */
// PIECE 0x43EAB0

// GLOBAL 0x43EAB0
int g_doujin_talk = 240;

// GLOBAL 0x43EAB4
int g_doujin_talk_count[25] = {
    4, 244, 2, 246, 7, 253, 3, 256, 2, 258, 6, 264, 6, 270, 2, 272,
    5, 277, 5, 282, 4, 286, 2, 288, 3
};

/* ---- race_run ---- */
// PIECE 0x43EEB8

// GLOBAL 0x43EEB8
int g_runner_run_cel[4] = {
    6, 7, 8, 9
};

// GLOBAL 0x43EEC8
int g_runner_tired_cel[20] = {
    10, 10, 11, 11, 10, 10, 11, 11, 10, 10, 10, 10, 11, 11, 10, 10,
    11, 11, 10, 10
};

// GLOBAL 0x43EF18
int g_runner_lie_cel[12] = {
    0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 3
};

// GLOBAL 0x43EF48
int g_runner_rest_cel[12] = {
    2, 2, 2, 1, 1, 1, 2, 2, 2, 3, 3, 3
};

// GLOBAL 0x43EF78
unsigned char g_runner_up_cel[19] = {
    4, 0, 0, 0, 5, 0, 0, 0, 5, 0, 0, 0, 5, 0, 0, 0, 5, 0, 0
};

/* ---- card_data ---- */
// PIECE 0x43EFB8

/* ---- init ---- */
// PIECE 0x43F0CC

/* ---- str ---- */
// PIECE 0x43F100

// GLOBAL 0x43F100
int g_kana_mode[2] = {
    0, 0
};

// GLOBAL 0x43F108
char g_kana_hiragana[136] = "　。「」、・をぁぃぅぇぉゃゅょっーあいうえおかきくけこさしすせそたちつてとなにぬねのはひふへほまみむめもやゆよらりるれろわん゛゜";

// GLOBAL 0x43F190
char g_kana_katakana[136] = "　。「」、・ヲァィゥェォャュョッーアイウエオカキクケコサシスセソタチツテトナニヌネノハヒフヘホマミムメモヤユヨラリルレロワン゛゜";

// GLOBAL 0x43F218
char g_digit_char[24] = "0123456789ABCDEF- ";

// GLOBAL 0x43F230
unsigned char g_digit_wide[32] = {
    130, 79, 130, 80, 130, 81, 130, 82, 130, 83, 130, 84, 130, 85, 130, 86, 130, 87, 130, 88,
    130, 96, 130, 97, 130, 98, 130, 99, 130, 100, 130, 101
};

// GLOBAL 0x43F250
unsigned char g_overflow_wide[4] = {
    129, 124, 129, 64
};

/* ---- menu_text ---- */
// PIECE 0x43F298

// GLOBAL 0x43F298
int g_menu_layer[8] = {
    0, 1, 2, 3, 4, 5, 6, 7
};

// GLOBAL 0x43F2B8
int g_menu_layer_on[20] = {
    8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23,
    24, 25, 26, 0
};

// GLOBAL 0x43F308
int g_menu_layer_w[28] = {
    300, 150, 150, 150, 150, 150, 150, 150, 150, 150, 150, 150, 150, 150, 150, 150,
    150, 80, 80, 80, 80, 80, 80, 80, 80, 80, 314, 0
};

// GLOBAL 0x43F378
int g_menu_layer_h[28] = {
    160, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
    30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 218, 0
};

// GLOBAL 0x43F3E8
int g_menu_layer_x[28] = {
    28, 24, 200, 24, 200, 24, 200, 24, 200, 24, 200, 24, 200, 24, 200, 24,
    200, 48, 150, 252, 252, 48, 150, 252, 48, 252, 24, 0
};

// GLOBAL 0x43F458
int g_menu_layer_y[28] = {
    289, 25, 25, 89, 89, 153, 153, 217, 217, 25, 25, 89, 89, 153, 153, 217,
    217, 320, 320, 320, 390, 364, 364, 364, 410, 410, 24, 0
};

// GLOBAL 0x43F4C8
char *g_button_text[38] = {
    "さおりんと一緒",
    "新作情報",
    "おまけシナリオ",
    "ミニゲーム",
    "生ハムレース",
    "神経衰弱",
    "リーフ愛の絆",
    "旧作紹介",
    "リーフネット",
    "ＭＩＤＩ",
    "キャラ人気",
    "ナイト雀鬼",
    "フィルスノーン",
    "雫",
    "痕",
    "イラスト・ＣＧ",
    "歌詞",
    "同人誌",
    "おわる",
    "もどる",
    "コーナー紹介",
    "見る",
    "開発秘話",
    "『夜の風』",
    "『ためいき』",
    "『初音』",
    "『楓の想い』",
    "ぼつ企画",
    "フィルス２",
    "ノベル３",
    "作品紹介",
    "操作説明",
    "原画",
    "おまけ",
    "音楽の部屋",
    "背景の色",
    "さおりん",
    0
};

// GLOBAL 0x43F560
int g_page_count[14] = {
    8, 4, 3, 3, 5, 6, 8, 4, 5, 6, 4, 3, 5, 0
};

// GLOBAL 0x43F598
int g_page_buttons[104] = {
    0, 1, 2, 3, 6, 7, 10, 18, 36, 31, 35, 19, 0, 0, 0, 0,
    20, 21, 19, 0, 0, 0, 0, 0, 20, 31, 19, 0, 0, 0, 0, 0,
    20, 31, 4, 5, 19, 0, 0, 0, 20, 15, 16, 17, 8, 19, 0, 0,
    20, 11, 12, 13, 14, 27, 34, 19, 20, 13, 14, 19, 0, 0, 0, 0,
    20, 21, 22, 32, 19, 0, 0, 0, 20, 23, 24, 25, 26, 19, 0, 0,
    20, 28, 29, 19, 0, 0, 0, 0, 20, 30, 19, 0, 0, 0, 0, 0,
    20, 21, 22, 33, 19, 0, 0, 0
};

// GLOBAL 0x43F738
char *g_view_button_text[4] = {
    "もどる",
    "すすむ",
    "み　る",
    "おわる"
};

// GLOBAL 0x43F748
char *g_cd_button_text[6] = {
    "もどる",
    "すすむ",
    "き　く",
    "とめる",
    "おわる",
    0
};

// GLOBAL 0x43F760
int g_talk_text[300] = {
    (int)"{c17b16　雫キャラクター人気投票r結果発表～！r　いえ～い、どんどんっ！k}",
    (int)"{c17b16　このランキングの得点はr製品に同封されているアンrケート葉書中の『本ソフトrであなたが好きなキャラクrターとその理由』という欄rを集計したものです。k}",
    (int)"{c17b16　それでは、早速いってみrようっ！k}",
    (int)"{c17b16第七位　１票　長瀬源一郎r第六位　２票　月島拓也r第五位　４票　主人公r第四位　５票　太田香奈子k}",
    (int)"{c17b16　ふんふん、まあここまでrは大半の想像どおりって感rじだね。r　やっぱり、あたしたちメrインヒロイン３人の勝負だrよね。k}",
    (int)"{c17b16　さて、それじゃあ、ドキrドキワクワクしながら発表rいくよっ！k}",
    (int)"{c17b16　第三位６票獲得・・・・rみずぴーこと、rrc18b16　　藍原瑞穂c17b16ちゃん！k}",
    (int)"{c17b16　メガネが似合う可愛い子。r　とっても健気な真面目っr子のみずぴーは、第三位。r　親友の太田さんを想う優rしいみずぴーの姿には、あrたしも思わずもらい泣き。k}",
    (int)"{c17b16　そんな彼女を支えてあげrたいっていう男の子の気持rちも、なんとなく解る気がrするなぁ、うんうん。k}",
    (int)"{c17b16　彼女を好きな理由は、r「けなげで優しくて一生懸r命なところが好き」r「応援したくなる」r「メガネっ娘だから」rなどなどでした。k}",
    (int)"{c17b16　じゃあ、次だよ。r　いってみよう！k}",
    (int)"{c17b16　第二位２９票獲得・・・rるりるりこと、rrc18b16　　月島瑠璃子c17b16ちゃん！k}",
    (int)"{c17b16　ちょっと不思議で謎めいrた女の子。r　それが電波少女の瑠璃子rちゃん。k}",
    (int)"{c17b16　いつもぽーっとしてて、rなに考えてるかよくわかんrないけど、なんていうか、r不思議とあたたかさみたいrなものも感じるんだよねぇ。k}",
    (int)"{c17b16　ちょっと大ボケ気味で、rマイペースなとこもあるけrど、とっても優しい女の子rなんだ。k}",
    (int)"{c17b16　好きな理由は、r「夕日のシーンが好き」r「レーザーが出るから」rなどなどです。k}",
    (int)"{c17b16　それじゃあ、いよいよ、r堂々の第一位の発表です！r　いっくよーーーーーー！k}",
    (int)"{c17b16　堂々の第一位６８票獲得rさおりんこと、rrc18b16　　　　新城沙織c17b16！k}",
    (int)"{c17b16　優勝はなんと、この・・rあたしだったりするのだぁr～～～～。k}",
    (int)"{c17b16　いえ～いっ！！r　みんな、ありがと～～！k}",
    (int)"{c17b16　いやぁ、みんな見る目がrあるねっ！r　この超世界級美少女、新r城沙織ちゃんを栄光の一位rにさせてくれるとは！k}",
    (int)"{c17b16　もう感謝感激雨あられ！r　今日はお赤飯炊いちゃおrう。k}",
    (int)"{c17b16　応援してくれた人の理由rは、「明るくて楽しい反面、r憶病なところもあって可愛rい」r「表情が豊かで見ていて楽rしい」k}",
    (int)"{c17b16「オッス、オラ、さおりがr気に入った」rなどなどでした。k}",
    (int)"{c17b16　みんなどうだった？応援rしてたキャラクターは上位rにランクインしてたかな？k}",
    (int)"{c17b16　このあたしが堂々の優勝rに輝くなんて、うれしーいrっ！r　これもみんなの応援のおrかげだよっ、ホント、ありrがとねっ！k}",
    (int)"{c17b16　これからも、あたしたちrリーフのキャラクターたちrに、熱い声援を送ってね！rgt700sおe・sねe・sがe・sいe・sチュッ！ek}",
    (int)"{c17b16　痕キャラクター人気投票r結果発表～！r　わ～、ドンドン、パフパrフ！k}",
    (int)"{c17b16　それでは十位から五位まrで一気に発表しま～す。k}",
    (int)"{c17b16第十位　１票　柏木耕一r第九位　２票　ガチャピンr第八位　３票　柳川裕也r第七位　４票　長瀬刑事r第六位　６票　相田響子r第五位　７票　小出由美子k}",
    (int)"{c17b16　…ということは、やはりr上位ベスト４は、柏木四姉r妹が占めたようです。k}",
    (int)"{c17b16　それでは・・・、柏木家r美人四姉妹の人気投票結果r発表～～～～～～っ！k}",
    (int)"{c17b16　第四位９９票獲得・・・r次女のrrc18b16　　柏木　梓c17b16ちゃ～ん！k}",
    (int)"{c17b16　はい。r　第四位は次女の梓ちゃんrでした。k}",
    (int)"{c17b16　キャラクター的には人気rが高かったみたいなんだけrど、作品内においてのラブrラブ度がいまいち低かったrために、やや票が伸びませrんでした。k}",
    (int)"{c17b16　これでシナリオがラブラrブだったら、一位に輝いたrかも知れませんね。k}",
    (int)"{c17b16　人気の理由は、r「ストレートな性格」r「ナイスバディがいい」r「元気なとこが好き」r「髪がショートだから」rなどなど。k}",
    (int)"{c17b16　続けていくよ！r　第三位は・・・k}",
    (int)"{c17b16　第三位１０２票獲得・・r四女のrrc18b16　　柏木初音c17b16ちゃ～ん！k}",
    (int)"{c17b16　第三位は末っ子の初音ちrゃんで～す。k}",
    (int)"{c17b16　とっても優しいいい子のr初音ちゃんは一家にひとりr欲しい理想の妹タイプ。r　あたしもこんな妹が欲しrいよ～っ！k}",
    (int)"{c17b16　裏シナリオでの不良初音rちゃんも意外と人気ポインrトが高いんだって。k}",
    (int)"{c17b16　人気の理由は、r「お兄ちゃんと呼ばれる」r「こんな妹が欲しい」r「うちのヨメさんとかえっrこしたい」rk}",
    (int)"{c17b16「素直で可愛い」rなどなど。r　まさに国民的な美少女だrよね。k}",
    (int)"{c17b16　さて、次いってみよー！k}",
    (int)"{c17b16　第二位１１０票獲得・・r三女のrrc18b16　　柏木　楓c17b16ちゃ～ん！k}",
    (int)"{c17b16　第二位は三女の柏木楓ちrゃん。r　無口で大人しい彼女は、rちょっとなぞめいた美少女。r　主人公に寄せる想いは誰rよりも強いんだよねっ。k}",
    (int)"{c17b16　妬けちゃう～！r　ヒューヒュー！r　じつは、このあたしと同r級生だったりするのだ。k}",
    (int)"{c17b16　好きな理由は、r「一途な思いを秘めたとこrろ」r「一目見た時から、オレのrハートは彼女のものに」k}",
    (int)"{c17b16「いじらしい」rなどなどでした。r　回想シーンのエディフェrルもまずまずの人気みたい。k}",
    (int)"{c17b16　さーて、来週のサザエさrんは？r　じゃなくて、堂々の第一r位は！？k}",
    (int)"{c17b16　堂々第一位１５０票獲得r長女のrrc18b16　　柏木千鶴c17b16さ～ん！k}",
    (int)"{c17b16　おめでとう、ございま～r～～すっ！r　堂々の一位に輝きましたrのは、長女の柏木千鶴お姉rさまで～～す！k}",
    (int)"{c17b16　綺麗だし、優しいし、とrっても素敵！r　う～ん、あたしも憧れちrゃうっ！r　この一位も、うんうん、r頷ける。k}",
    (int)"{c17b16　劇中では、悲しいお別れrシーンとかもあって薄幸のrヒロインって感じの彼女。k}",
    (int)"{c17b16　そんな千鶴お姉さまの笑r顔が見られるハッピーエンrドで好きになった人も多いrのでは？k}",
    (int)"{c17b16　人気の秘密は…r「優しさと冷酷さの二面性rのギャップがぐー」r「年上はいいッスね。…rイヤ、それだけじゃないんrですが･･･」rk}",
    (int)"{c17b16「助けてあげたい」r「すねた顔が可愛い」rなどなどでした。k}",
    (int)"{c17b16　さて、痕キャラ人気コンrテスト。r　どうだった？r　みんなの好きなキャラクrターは上位にランクインしrてたかな？k}",
    (int)"{c17b16　今回は千鶴さんが堂々のr優勝に輝いたけれども、柏r木四姉妹はみんなそれぞれr同じくらい人気があるみたrい。k}",
    (int)"{c17b16　あたしたちも負けちゃあrいらんないねっ！k}",
    (int)"{c17b16　これからも、あたしたちrリーフのキャラクターたちrに、熱い声援を送ってね！rgt700s愛e・sしe・sてe・sるe・sチュッ！ek}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{c17b16　知る人ぞ知るリーフの記r念すべきデビュー作は、な、rな、な、なんと！r　麻雀ゲームだったの。r　意外でしょ？k}",
    (int)"{c17b16　その名もrr　『c18b16ＤＲ２ナイト雀鬼c17b16』rr　ＤＲ２はドラドラと読んrでね！k}",
    (int)t_44197C,
    (int)"{c17b16　ＡＶＧ麻雀と通常対戦のr二つのモードがあって、ＡrＶＧ麻雀モードを選ぶと、rストーリーが展開するの。k}",
    (int)"{c17b16　主人公…つまりプレイヤrーは、不気味なお屋敷の中rをさまよいながら、お店でrアイテムを買ったりしながrら・・・、k}",
    (int)"{c17b16　行く手をはばむ女の子モrンスターたちを麻雀勝負でr倒していくのだ。k}",
    (int)"{c17b16　し、し、しかも！r　負けた女の子は脱ぎ脱ぎrするらしいですぜ旦那、うrっひっひ。r　こりゃもう生唾ゴックンrでやんしょ？k}",
    (int)"{c17b16　原画はおなじみ、ドリルrキン…もとい水無月パパ。r　サウンドはＦＭ、ＭＩＤrＩ両対応。k}",
    (int)"{c17b16　さらに、おまけにミューrジックＣＤとオリジナルポrスターもついて、超お得なr７８００円！rk　でも廃盤（笑）k}",
    (int)"{c17b16　また、ＣＤ－ＲＯＭドラrイブをお持ちの方は、おまrけＣＤでゲームをすることrも可能です。k}",
    (int)"{c17b16　いま流れてる、このノリrノリのテクノサウンドをバrックに麻雀をプレイするのrもおつでしょ！？k}",
    (int)"{c17b16『ＤＲ２ナイト雀鬼』r対応機種r　ＮＥＣ／ＰＣ－９８０１r　ＰＣ－９８２１シリーズr１９９５年２月２４日発売r８８００円　絶版（笑）k}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{c17b16　リーフの第二作目は、こrれまたなんと驚きのロールrプレイングゲームなのだ。k}",
    (int)"{c17b16　タイトルはr　『c18b16Ｆｉｌｓｎｏｗｎc17b16』r　フィルスノーンって読むrんだよ～。r　辞書を調べても載ってなrいよ。k}",
    (int)"{c17b16　超カッチョイイオープニrングデモから始まって、息rもつかせぬ経験値かせぎがr…じゃなくて、ストーリーrが始まるの。r　画面も超綺麗なんだよ！k}",
    (int)"{c17b16　４００ラインのフル画面rスクロールをしながら、雨rや雪が降るなんて、こりゃrプログラマー泣かせなゲーrムだわ～。k}",
    (int)"{c17b16　プロのアニメーターさんrが手掛けたという迫力の戦r闘シーンも必見だね！r　まさに気合いの入った本r格派のＲＰＧだっっっ！k}",
    (int)"{c17b16　それに音楽は…なんと、r全部で４０曲以上にも及ぶrんだって！k}",
    (int)"{c17b16　初回生産分の３０００本rには、ナイト雀鬼と同じよrうに、おまけで音楽ＣＤがrついてたんだよ～。k}",
    (int)"{c17b16　もちろんムフフシーンもrあるよ。r　原画は同じく水無月おとrーちゃんね。k}",
    (int)"{c17b16『Ｆｉｌｓｎｏｗｎ』r対応機種r　ＮＥＣ／ＰＣ－９８０１r　ＰＣ－９８２１シリーズr１９９５年８月３日発売r９８００円k}",
    (int)"{c17b16}",
    (int)"{c17b16　三作目は、リーフ・ビジrュアルノベルシリーズ…なrんてご大層に銘打って発売rされたソフトで、このあたrし、新城沙織の主演作であrる『c18b16雫c17b16』。しずくと読むの。k}",
    (int)"{c17b16　ノベルというだけあって、rいわゆる、絵や音を通じてrストーリーを読むソフトなrんだよね。k}",
    (int)"{c17b16　全シーンフル画面のＣＧr上に、ドデカフォント…おrっきな文字が表示されて、r臨場感溢れるサウンドを聴rきながら物語を楽しむの。k}",
    (int)"{c17b16　ストーリーは、狂気を主r軸にした学園サイキックホrラーなんだって。k}",
    (int)"{c17b16　毒電波とかいうよく解んrない超能力が飛び交う痛快rアクション…じゃなくて、r切ない恋の物語なんだ。k}",
    (int)"{c17b16　もちろんストーリーはマrルチに展開して、そのエンrディングもさまざま。r　原画は水無月パパリン。k}",
    (int)"{c17b16　いちおう私が主役なんだrけど、他にもみずぴーとかrるりるりも出演してるの。k}",
    (int)"{c17b16　ちょっと恥ずかしいシーrンもあるからアレなんだけrど…、できればみんな雫をrプレイして、あたしを幸せrに導いてね！k}",
    (int)"{c17b16リーフ・ビジュアルノベルrＶｏｌ．１『雫』r９８版r１９９６年１月２６日発売r８８００円　好評発売中！k}",
    (int)"{c17b16ＷＩＮ９５版r１９９６年６月２８日発売r８８００円　好評発売中！k}",
    (int)"{c17b16　第四作目は、リーフ・ビrジュアルノベルシリーズのrＶＯＬ２『痕』。r　当て字だけど、きずあとrって読むの。k}",
    (int)"{c17b16　『雫』をさらにバージョrンアップしたシステムを採r用したノベルソフト。k}",
    (int)"{c17b16　内容は、サスペンス、ホrラー、ＳＦ、ラブコメとマrルチに展開。r　人と人との絆がテーマなrんだって。k}",
    (int)"{c17b16　怒ると恐い千鶴さんや、r男まさりの梓ちゃん、大人rしい楓ちゃん、可愛い初音rちゃんたち四姉妹が登場すrるよ！k}",
    (int)"{c17b16　原画はもちろん水無月徹rちゃん。k}",
    (int)"{c17b16　雫が学園内ストーリーだrったのに対して、痕は町ひrとつが舞台。r　登場キャラも増えて賑やrかだし、結構雫とは違ったr印象を受けると思うよ。k}",
    (int)"{c17b16　とにかくこれは、一度くrらいは絶対にやらなきゃっrて感じだネ！k}",
    (int)"{c17b16リーフ・ビジュアルノベルr第２弾『痕』r９８版・ＷＩＮ９５版r１９９６年７月２６日発売r８８００円　好評発売中！k}",
    (int)"{}",
    (int)"{}",
    (int)"{c17b16　それじゃあ、開発スタッrフからのコメント、行ってrみようか～！k}",
    (int)"{c17b16　それでは、開発秘話なんrかをスタッフのみんなに聞rいてみよう。おーっ！k}",
    (int)"{c17b16　それじゃ、開発スタッフrのコメントでも行きますかr～！k}",
    (int)"{c17b16　それじゃ、開発スタッフrのコメント、どうぞ～！k}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{c17b16原画マンr【水無月トオル】rr　絵をかきました。r　この頃は、ドリルキングrというペンネームでした。r（ふざけすぎ）k}",
    (int)"{c17b16ＣＨＩＰＥＲr【ラー・Ｙｏｕ】rr　なつかしーなー。r　まぁ、色々と忙しい時期rでした。k}",
    (int)"{c17b16ＣＧ・パッケージr【鳥の】rr　あ～、こんなんあったあrった。r　そういえば、パッケージr背景の開発中に『赤ザク』rの強襲を受け（ウソ）背景rは流れ弾で転倒。r　のちに大破、一週間ほどrの無重力の中をさまよう。r（すんげ～地震でした）k}",
    (int)"{c17b16ＣＧr【ＫＥＮ２】rr　やはり雀鬼での思い出？rと言えばモニターが転げ落rち、棚が倒れ、キーボードrが壊れ、１人寂しく徹夜でr塗っていたＣＧのデータもrモチロンぶっ飛んだあの地r震の夜だろう。k}",
    (int)"{c17b16素人音楽マンr【ＤＯＺＡ】rr　雀鬼か・・・。r　あれからもう約２年か。r　この頃は音楽の指定が特rに無く作りやすかったな～。r　この頃は今より金銭面やr仕事など色々辛かったが、rなんか楽しかったです。r　関西大震災恐かったな～。r　阪急伊丹駅、崩れたな～。r　開発のみんな『雀鬼』とrくれば『地震』やな～。k}",
    (int)"{c17b16ＣＧ・プログラマーr【生ハム】rr　サブプログラマーとしてrだけど、私としては初仕事rだったのだ（ほんのちょっrとだけどね）。r　このときは主にビジュアrルＣＧ塗ってたはず？r　できたての会社だったのrで、就業時間がまったく決rまっていなかった。いつ働rいてもよかったので、昼寝rて夜遊んで・・働いていたrつもり。r　ゲーム開発のノウハウがrなく、右も左もわからぬまk}",
    (int)"{c17b16まに足突っ込んでかき回しrてたらできあがったようなr作品・・・・・・・・・・rやっぱ売れんかった（原因rは多々ある）。r　いきなり会社存亡の危機r・・・・・・・・・つづく。k}",
    (int)"{c17b16部外者r【高橋（ろでます）龍也】rr　ナイト雀鬼が発売した頃r僕はまだこの会社に入社しrてませんでした。r　でも原画を描いていたあrの男が、さも得意げにわざrわざ家まで郵送してきたのrで、自宅のマシンでプレイrしました。r　原画を描いてる奴は、ケrモノ少女とかモンスター少r女とかが大好きで、大昔のrＨゲーム『カ○スエン○ェrル』を名作と崇めているよrうな男なので、モロに趣味k}",
    (int)"{c17b16が出てますね。k}",
    (int)"{c17b16プログラマーr【にのまえはじめ】rr　Ｆｉｌｓｎｏｗｎは私がrリーフに入って初めて作っrた作品です。r　今思えば、この作品が一r番辛かったし、また、作っrていて一番楽しかった作品rですね。r　ＲＰＧというジャンル的rにも好きでした。r　しかし、とにかく時間がrないので辛かった。r　どの作品でもそうですがrマスターアップ前は神のドrリンクを片手に、睡魔と戦k}",
    (int)"{c17b16いながら、細胞内の全てのrエネルギーを燃焼させて仕r事をしています。r　やってるときは「はよ終rわれ、はよ終われぇ」と思rっているのですが、後で振rり返ってみると、その忙しrい時期が一番楽しかったよrうに思えます。r　「みんなと一緒に何か作rってるぞー」っていう感じrがえもいわれず好きです。r　アップの後は、楽しみにrしていた祭りが終わってしrまった様な寂しさを感じまrす。r　この感動を味わいたいかk}",
    (int)"{c17b16ら辛いマスターアップにもr耐えられるんでしょうね。r　でも、最近、体力の限界rと衰退を感じるので次のマrスターアップを乗り越えらrれるか不安です。r（でも、今度パラグライダrーしにいくぞ！鳥だ！鳥にrなるんだ！）k}",
    (int)"{c17b16原画マンr【水無月トオル】rr　絵をやってます。r　この頃は、ドリルキングrやらキャプテＪやらカンスrウやら、どれを使っていたrやら。（ポリシーがない）r　水無月のくせに、おかしrいね。k}",
    (int)"{c17b16ＣＨＩＰＥＲr【ラー・Ｙｏｕ】rr　うーん。r　これも忙しかったなー。r　まぁ、マップチップの勉r強になりました。k}",
    (int)"{c17b16キャラチップ・モンスターr【ＫＥＮ２】rr　マスターアップの前夜にrいきなり追加パターンの発r注がきたりといろいろあっrたけど個人的には一番楽しrかった様な気がする。k}",
    (int)"{c17b16ＣＧ・パッケージr【鳥の】rr　あ～、こんなんあったあrった。r　そういえば、パッケージr用のセル画と背景・・・。r　ハァー思い出したくないrなぁ～。r　そうやっ、バトル用の背r景・・・。r　ハァー、見たくもないなrぁ～。k}",
    (int)"{c17b16音楽マン？r【ＤＯＺＡ】rr　この頃からＣＧの仕事もrやり始めました。r　ＣＧ辛かったな～。r　特にフィルスノーンのタrイトルを塗るのが辛かったrな～・・・・・・・あれ？r　音楽の仕事はいったい？k}",
    (int)"{c17b16ＣＧ・プログラマーr【生ハム】rr　なんといきなり戦闘部分rのプログラム担当になってrしまったよよよよよ・・・。r　これはがんばらねばと思rいつつやろうと思ったが、rゲームの仕様書はどこに？rへっ？ないっ？！r　戦闘システムの企画もやrらされてしまった。k}",
    (int)"{c17b16その後・・・。rrおれr「できたでー、こんなんでrえーかちょい見てー」rみんなr「ここはこーしてあーしてr」rおれr「ふむふむ」rrしばらく・・・。rrおれr「できた見てー」rみんなr「あーしてこーして」k}",
    (int)"{c17b16おれr「はいはい」rrそれから・・・。rrおれr「こんなんでえーか」rみんなr「こんなんできんの？」rおれr「へいへい」rrそして・・・。rrおれr「見てー」k}",
    (int)"{c17b16みんなr「こーして」r・r・r・rえーかげんにせーよ（怒）。r　そんなにいろいろ意見がrあるんなら、誰か他の人にrやってもらえばよかったとr後悔した・・・。k}",
    (int)"{c17b16部外者r【高橋（ろでます）龍也】rr　今となっては手前ミソなr意見なんですが、入社前にrプレイした僕は、かなり出r来の良いゲームだなと思いrました。r　続編は、企画段階で没にr（笑）r　僕はフィルスノーンのよrうな気合いの入ったＲＰＧrをもう一度やりたいのですrが、この作品で力を使い果rたしたのか、スタッフはとrても嫌がってます（笑）r　もう一度やろうぜ～。k}",
    (int)"{c17b16プログラマーr【にのまえはじめ】rr　「雫」はリーフ初のＡＤrＶ（ノベル？）でした。r　プログラム的には前作にr較べてはるかに楽でしたがr他のパートの進行が遅れてrいたのが辛かったですね。r　初めはＦｉｌｓｎｏｗｎr２を作ろうとしてたし。r　途中で他の仕事（秘密）rもやってました。r　あ、あと、漢字書きましrた。k}",
    (int)"{c17b16企画・脚本r【高橋（ろでます）龍也】rr　僕の企画脚本デビュー作rです。r　思い出がいっぱいです。r　まさか入社早々に、いきrなり小説形式でシナリオをr書かされることになろうとrは思いもしませんでした。r　狂気をテーマに人間の精r神世界を～、などとよく取rり上げられたりするのですrが、実は単に精神障害の女rの子を描きたかっただけなrのかも（笑）r　それにしても、毒電波とk}",
    (int)"{c17b16いう言葉があんなにマイナrーだったとは知りませんでrした。k}",
    (int)"{c17b16原画マンr【水無月トオル】rr　絵を描きました。絵が変rわる途中だったので非常にrヘボまりぐあいが高いですr（昔が良い訳ではないが）r　しかし、そこそこ売れてr良かったっス。k}",
    (int)"{c17b16コギャルハンターr【ラー・Ｙｏｕ】r　おほほほーっ！！この頃rから段々性格が変わってきrましたね。r　えっ？別にワシの事は、r誰も聞いてないって？k}",
    (int)"{c17b16背景ＣＧr【鳥の】rr　あ～、こんなんあったあrった。r　あぁぁ、目の前の大量仕r事・・・ハァ～、セル画しrようか・・・。r　ムギャー、なんでフル画r面のグラフィックばっかりrやねん～。r　なんでやねん。r　なんでやねん・・・・。k}",
    (int)"{c17b16ＣＧr【ＤＯＺＡ】rr　おぉ！担当がＣＧになっrてるぞ。r　このまま俺は、グラフィrッカーへと流れてしまうのrか？r　他の仕事をしてたので曲rの方は３曲しか、受け持っrてません。r　アルペジオ、ばんざ～いr！（謎）k}",
    (int)"{c17b16ＣＧ・プログラマーr【生ハム】rr　私としては、あまり記憶rに残っていない作品なのだ。r　確かビジュアルＣＧ塗っrたはずなんだけど・・・・rうーん思いだせん。r　他になんかやったっけ？k}",
    (int)"{c17b16デバッカーr【ＫＥＮ２】rr　実はデバッグをチョロっrとしただけでほとんど開発rに携わってなかったが、スrタッフスクロールで一番最r後のスペシャルサンクスのr所で画面を１人占めにしてr名前が写し出されていて、rちょっと、おいしいと思っrた。k}",
    (int)"{c17b16プログラマーr【にのまえはじめ】rr　９８のプログラムは前回rの「雫」と同じなので結構r楽でした。r　前半は、「雫」のＷｉｎr９５版を作ってました。r　Ｗｉｎｄｏｗｓを触るのrは初めてだったので、操作rを覚えるだけでも苦労しまrした。r　マスターアップ前は、例rに違わずどたばたしてましrた。r　営業の子の手も借りてやrってました。k}",
    (int)"{c17b16　この作品あたりから「こrのソフトがこけたら会社つrぶれるぅ」指数が下がってrきました。k}",
    (int)"{c17b16原画マンr【水無月トオル】rr　絵をやっております。r　前にも書きましたが絵がr変わってもこの程度。r　もしタイムマシンがあっrたら、この絵をかいてる時r代に戻って「おぉ、これ結r構いける絵かけたんちゃうrの？」とか思っている昔のrバカ者に１時間半位、説教rたれてやりたいです。r　けど、そこそこ売れたのrで説教は３０分にします。k}",
    (int)"{c17b16ＣＨＩＰＥＲr【ラー・Ｙｏｕ】rrうーん、まぁイベントＣＧrは大変勉強になりました。r　１６色パレットフェチなrので、１６色ＣＧからぼちrぼち離れてゆくと思うと少rし悲しいね。r　２５６ＣＧなんかも、少rし経つとフルカラーＣＧがr主流になったりして・・・r　あっ、ＣＧの話しばかりrだけどゆるしておくれ、もrう年じゃからのー。k}",
    (int)"{c17b16企画・脚本r【高橋（ろでます）龍也】rr　リーフ２作目にて、開発rで地獄を見た作品。r　毎晩半泣きで作業机に向rかっていました。r　ですが、難産だったがゆrえに、今となってはとてもr可愛く思える作品です。r　柏木四姉妹を応援してくrれている皆さん、ありがとrう！　嬉しいです！r　続編希望の声を寄せていrただいた皆さん、ありがとrう！　僕も描きたいです！k}",
    (int)"{c17b16　だけど、あの開発中の地r獄だけは、正直もう見たくrありません(笑)k}",
    (int)"{c17b16ＣＧr【ＫＥＮ２】rr　とにかく疲れた。r　しかし、その分アップしrた時の解放感も一番大きかrったと思う。r　長瀬のおじさんを塗る事rもできたし。（おやじマニrアかもしれない）k}",
    (int)"{c17b16背景ＣＧr【鳥の】rr　オッス、オラＤＯＺＡ！r　オラ聞いてねぇぞ！r　グラフィックなんて。r　ええっ！オラがサウンドrに戻るためには、ドＯゴンrボールを・・・。r　じゃ、オラ、元に戻らなrくていいや。r　それよりオラ、腹へった。r　早く家に帰ってナマの飯rが食いてえぞ。r　などとサウンドチーフのrＤＯＺＡ様がおっしゃいまrした。k}",
    (int)"{c17b16音楽マンr【ＤＯＺＡ】rr　俺、そんな事言ったかなr～？（笑）r　痕の曲は、雫がアルペジrオが多かったのでなるべくrひかえました。r　ＤＯＳ版とＷＩＮ版が同r時発売なんで、ＭＩＤＩ、rＦＭ、ＣＤ版と作らないとrいけなかったのでしんどかrったです。r　ＣＤ版は時間が全然なくr失敗した曲なんかも結構あrるし。r　しかし、今回からＣＧのk}",
    (int)"{c17b16塗りが辛くなったな～。k}",
    (int)"{c17b16ＣＧ・プログラマーr【生ハム】rr　この頃私は、ウィンドウrズ９５のプログラムのお勉r強中のはずだった・・・。rr　ある日（ある日）r　森の中（森の中）r　くろさんに呼ばれた・・r　・・・・・・・・・・・r　くろさんの言うことにゃrr「ＣＧ手伝ってくれへん」rr「えーけどべつに・・・」r（しっ、しまった）。k}",
    (int)"{c17b16　それは、マスターアップr一月前の出来事でした。r　それから私は馬車馬のごrとく働き続けたのでした。r・・・・・・・・おちまい。rr　あと栄養ドリンクは続けrて飲むとだんだん効果時間rが短くなってくることを身rをもって体験した。k}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{c17b16　第一回リーフ『キャラクrター人気投票』発表のコーrナー！k}",
    (int)"{c17b16　このコーナーでは、雫とr痕に登場するキャラクターrの人気を集計して、そのラrンキングを発表しちゃいまr～す！k}",
    (int)"{c17b16　得点は、雫や痕のパッケrージに入ってるアンケートrハガキから集計されました。rk}",
    (int)"{c17b16　さあ、栄誉あるキャラ人r気ナンバーワンの名は、誰rの頭上に輝くでしょうか！k}",
    (int)"{c17b16　さあ、わくわくしながら、r『雫』r『痕』rの２項目から選んでね！k}",
    (int)"{c17b16　ミニゲームで遊ぼうのコrーナー！！k}",
    (int)"{c17b16　このコーナーでは、なんrとっ、愉快なミニゲームがr遊べちゃうのだ！r　しかもっ、頑張った人にrは、ちょっとムフフなご褒r美もあったりしちゃう！k}",
    (int)"{c17b16　それじゃあ、r『生ハムレース』r『神経衰弱』rのふたつから選んでね。r　どっちで遊ぶ？k}",
    (int)"{c17b16　リーフ作品ライブラリのrコーナー！k}",
    (int)"{c17b16　このコーナーでは、これrまでにリーフが発表してきrた４作のゲームを簡単に紹r介しちゃいま～すっ！k}",
    (int)"{c17b16　『ナイト雀鬼』なんて、rとっても懐かしい作品もあrるよ！k}",
    (int)"{c17b16　んじゃあ、r『ナイト雀鬼』r『フィルスノーン』r『雫』・『痕』rどのタイトルから見る？r　セレクトぷり～ず！k}",
    (int)"{c17b16　このコーナーは、リーフr開発スタッフとユーザーのrみんなをつなぐ心の掛け橋、r題して『愛の絆』のコーナrーにゃりん！k}",
    (int)"{c17b16　ええーっと、つまり解りrやすくいうと、皆さんからr寄せられた『作品』をどーrんと紹介しちゃおうっていrうコーナーなのだ！k}",
    (int)"{c17b16　それじゃあ、r『イラスト・ＣＧ』r『同人誌』・『歌詞』r『リーフネット』rの４項目から選んでね！r　レッツセレクトにゃりん。k}",
    (int)"{c17b16『痕』歌詞発表のコーナー。r　このコーナーではリーフr・愛の絆係に送られてきたr『痕』の曲に合わせた歌詞rを発表しちゃいま～す。k}",
    (int)"{c17b16　とっても素敵な歌詞を送rってくれた、神奈月☆神楽rさん、山田雅章さん、ＰＡrＣＯさん、本当にどうもあrりがとうね～！k}",
    (int)"{c17b16　リーフの音楽スタッフ一r同、狂喜乱舞（狂ったようrに喜んで乱れて舞って）しrてたよ～。k}",
    (int)"{c17b16　まだまだ募集してるから、rみなさんもどんどん歌詞をr送ってくださいね～！r　特にあたしの曲、大募集rだよ！k}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{c17b16　同人誌紹介のコーナー。rk　なんとっ！驚きだけど、rこのひろーい世の中には、rリーフ作品の同人誌を作っrてくれる素晴らしい方々がrいらっしゃるのだっ！k}",
    (int)"{c17b16　んでっ！このコーナーでrは、そんな『リーフ・愛のr絆係』に送っていただいた、r同人誌などを紹介しちゃおrうと思いまーす！k}",
    (int)"{c17b16　それにしても、同人誌まrでできちゃうなんて、リーrフも随分と出世したもんだrねぇ、うんうん！k}",
    (int)"{c17b16　同人誌っていったら、まrさに愛の結晶って感じだもrんね。k}",
    (int)"{c17b16　ポストに届けられたときrはもう、開発スタッフ全員r大感激！あたしもすっごくr嬉しいよっ！k}",
    (int)"{c17b16　素敵な本を作ってくれたr皆様、ほんとにありがとうrございました。rk　みんなも本を作って、どrんどんリーフに送っちゃおrうよ！k}",
    (int)"{c17b16リーフＮＥＴ紹介r　ただ今、リーフではオフrィシャルＮＥＴを開いてるrんだ。rその名も『リーフＮＥＴ』r・・・・・・まんまだぁ！k}",
    (int)"{c17b16　１回線、２４時間、２８r８００ｂｐｓでホストプロrグラムは、ＭＰＮ－ＢＢＳrＶｅｒ　３．００だよ。k}",
    (int)"{c17b16　ＭＰＮ－ＢＢＳは、r『ＫＴ－ＢＢＳ』r『ＲＴ－ＢＢＳ』r『ＮＥＴ－ＣＯＣＫ』rの自分に合った３つのモーrドから選べるよ。k}",
    (int)"{c17b16　雫・痕の店頭デモや差分rファイルなんかもアップさrれてるよ～。r　一度、遊びに来てみてね。k}",
    (int)"{sc17b16『リーフＮＥＴ』r●回線数・・・・１回線r●運営時間・・・２４時間r●モデム・・・・r　　　　２８８００ｂｐｓek}",
    (int)"{sc17b16●ホスプロ・・・r　　　　　ＭＰＮ－ＢＢＳr●回線番号・・・r　　　０７２７－r　　　　　８３－７１２６ek}",
    (int)"{c17b16　ＣＧ・イラスト発表のコrーナーr　このコーナーでは、『リrーフ・愛の絆係』に送ってr下さったイラストとＣＧをr紹介するコーナーで～す。k}",
    (int)"{c17b16　フルカラーＣＧで送ってrくださった人には悪いんだrけど、２５６色に変換させrてもらいました。k}",
    (int)"{c17b16　正確には２００色まで減r色してるんで、元の美しさrが出てないＣＧなんかもあrるかも知んないけど、ゆるrしてちょうだいね。k}",
    (int)"{}",
    (int)"{}",
    (int)"{c17b16　『夜の風』だよ。　このr曲は、なんと脚本の高橋さrんが作曲したんだって。r　本当は石川さんが作るはrずだったんだけど、スランrプで描けなかったのね。k}",
    (int)"{c17b16　ちょっと戦○リ入ってるrけど、それもみーんな、編r曲した石川さんのせいなんrだって！k}",
    (int)"{c17b16「千鶴さんのエンディングrをイメージして書きました。r普段は作詞なんてしないのrで大変でした」k}",
    (int)"{c17b16　…とは、歌詞を送ってくrれた大田区の神奈月☆神楽rさんからのコメントだよ。r　素敵な歌詞、どうもありrがと！　千鶴さんの切ないr心がよく表れてるよね！k}",
    (int)"{c17b16　それじゃあみんな、レッrツ・シング・ア・ソング！k}",
    (int)"{c17b16　痕の『ためいき』の詞でrすね。r　この曲は痕の締め切り一r週間ぐらい前に、中上さんrが滑り込みセーフで完成さrせた曲なんだって。k}",
    (int)"{c17b16「小説は僕のライフワークrなのでよく書きますが、作r詞は初めてなので苦しみまrした。短い言葉で多くのこrとを伝えるのは本当に難しrいですね」k}",
    (int)"{c17b16　…とは作詞をしてくれたr兵庫県の山田雅章さんのコrメントです。r　本当にありがとう！k}",
    (int)"{c17b16　ほいじゃあみんな、レッrツ・シング・ア・ソング！k}",
    (int)"{c17b16　可愛い初音ちゃんの曲、r『初音』だよ。r　これも先ほどとおんなじr兵庫県の山田雅章さんの作r品だよ。k}",
    (int)"{c17b16「本当はデュエット曲にしrようと思っていたのですが、r全然デュエットじゃない歌r詞になってしまいました」k}",
    (int)"{c17b16　これまた素敵な歌詞どうrもありがとうございました。r　痕本編のストーリーに沿rって、初音ちゃんのほのかrな想いを詩にしてくれましrた。k}",
    (int)"{c17b16　それじゃ、みんな、レッrツ・シング・ア・ソング！k}",
    (int)"{c17b16　次は痕の『楓』の曲だよ。r　楓ちゃんのテーマ曲は柏r木四姉妹の中では唯一、マrイナー調の曲なんだよね。k}",
    (int)"{c17b16　そんな曲に素敵な詞と曲r名を考えてくれたＰＡＣＯrさん、どうもありがとうごrざいました。k}",
    (int)"{c17b16　そんじゃ、みんな、レッrツ・シング・ア・ソング！k}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{c17b16s『c18c19僕の新型爆弾c17b16』rr　　　ホフらんち戦線　様r　　　　オフセット４０Ｐek}",
    (int)"{c17b16　とっても綺麗な雫本だよ。r　本編ストーリーの外伝的rな短編漫画が中心。r　主にみずぴーがメインかrな。k}",
    (int)"{c17b16　たくさんの方が参加してrくれていて、内容も、漫画rイラスト、コラムとこれまrた盛りだくさん。k}",
    (int)"{c17b16　雫ファンならもちろんだrけど、そうでない方にもおrすすめの一冊！k}",
    (int)"{c17b16s『c18c19らくがきＮＯＴＥr　　　　　　Ｖｏｌ．７c17b16』rr　へっぽこぽこぽこr　　　ぽこのすけＧＸ　様r　　　　　　コピー２２Ｐek}",
    (int)"{c17b16　へっぽこさんのイラストr集ですね。r　雫、痕のかわいいイラスrトなんかもあって、これはrもう、Ｖｏｌ．１から全部r集めるっきゃないよね。k}",
    (int)"{c17b16s『c18c19毒電波通信c17b16』r『c18c19毒電波通信Ⅱc17b16』r『c18c19毒電波通信ＳＰc17b16』rr　　ＰＬＡＹ　ＨＯＵＳＥr　　　　　　　　小林　様ek}",
    (int)"{c17b16s『毒電波通信』r　　　　　　コピー１４Ｐr『毒電波通信Ⅱ』r　　　　　　コピー１０Ｐr『毒電波通信ＳＰ』r　　　　オフセット３６Ｐek}",
    (int)"{c17b16　まるまるぜーんぶ雫本。r　ぼのやまさんの個人誌だrよ。k}",
    (int)"{c17b16　一冊目はあたしこと沙織rがメインで、二冊目はみずrぴーがメイン、その２冊にrプラスアルファが加わってr毒電波通信ＳＰになってるrの。k}",
    (int)"{c17b16　ショートの漫画にイラスrト、コラムと内容は盛りだrくさん！r　まさに雫ファンのためのr本といえるね！k}",
    (int)"{c17b16s◇ｅ－ｍａｉｌrr　ｓ＿ｙａｍａｄａ＠ｓｔr　．ｒｉｍ．ｏｒ．ｊｐek}",
    (int)"{c17b16s◇ＵＲＬrr　ｈｔｔｐ：／／ｗｗｗ．r　ｓｔ．ｒｉｍ．ｏｒ．ｊr　ｐ／～ｓ＿ｙａｍａｄａek}",
    (int)"{c17b16s『c18c19はっぱのほんc17b16』rr　　童遊舎　神戸大助　様r　　　　　　コピー２０Ｐek}",
    (int)"{c17b16　全編痕のイラスト＆攻略r本だよ。r　これさえあれば、あなたrも痕マスターになれるぞ！k}",
    (int)"{c17b16　柏木四姉妹のそれぞれのrアニパロ的なイラストもいrいよねっ。r　内容はイラストにコラムrと、そして、痕の攻略フロrーチャートがついてる。k}",
    (int)"{c17b16s『c18c19われめデジタルc17b16』rr　むてけいファイヤー　様r　　　　　　コピー１２Ｐek}",
    (int)"{c17b16　前半部分が『痕』ネタだrよ。ツボをおさえた『痕』r４コマ漫画が、ほのぼの＆rパンチの効いたギャグで、rベリナイス！思わず、うぷrぷっと笑っちゃう！k}",
    (int)"{c17b16s『c18c19たれめパラダイス　　　　　　Ｖｏｌ．３c17b16』rr　むてけいファイヤー　様r　　　　オフセット９０Ｐek}",
    (int)"{c17b16　とってもカラフルな本なrんだ。少し雫ねた関係のイrラストがのってるよ。でもrね、内容のほうは満足間違rいなしのでき。k}",
    (int)"{c17b16　フルカラーＣＧの漫画なrんかもあってなかなか作りr込まれた作品なのだっ！！k}",
    (int)"{c17b16s◇ｅ－ｍａｉｌrr　ＳＤＩ００５５９＠ｎｉr　ｆｔｙｓｅｒｖｅ．ｏｒr　．ｊｐek}",
    (int)"{c17b16s◇ｅ－ｍａｉｌrr　ｙｕｉｃｈｉ＿ｍ＠ｓｔr　．ｒｉｍ．ｏｒ．ｊｐek}",
    (int)"{c17b16s◇ＵＲＬrr　ｈｔｔｐ：／／ｗｗｗ．r　ｓｔ．ｒｉｍ．ｏｒ．ｊr　ｐ／～ｙｕｉｃｈｉ＿ｍr　／ek}",
    (int)"{c17b16s『c18c19別冊少女し～し～ＤＸc17b16』rr　むてけいファイヤー　様r　　　　オフセット５０Ｐek}",
    (int)"{c17b16　この本のテーマは、え～rと・・・・・・・・・・、rお、おしっこなんだって。r　全編、おしっこ関係の漫r画・イラストなの。もちろrん私達のも・・・。k}",
    (int)"{c17b16　カラーのページがとってrも多く内容の濃い作品だかrらマニア必見だね。k}",
    (int)"{c17b16s◇ｅ－ｍａｉｌrr　ＳＤＩ００５５９＠ｎｉr　ｆｔｙｓｅｒｖｅ．ｏｒr　．ｊｐek}",
    (int)"{c17b16s◇ｅ－ｍａｉｌrr　ｙｕｉｃｈｉ＿ｍ＠ｓｔr　．ｒｉｍ．ｏｒ．ｊｐek}",
    (int)"{c17b16s◇ＵＲＬrr　ｈｔｔｐ：／／ｗｗｗ．r　ｓｔ．ｒｉｍ．ｏｒ．ｊr　ｐ／～ｙｕｉｃｈｉ＿ｍr　／ek}",
    (int)"{c17b16s『c18c19ケンカ番長c17b16』rr　　　　御幸スタジオ　様r　　　　　　コピー４６Ｐek}",
    (int)"{c17b16　ゲーム風シナリオの中にr雫のキャラが出演！r　根性戦隊に仲間入りしたrあたしたちの大活躍が楽しrめるパロディもの。k}",
    (int)"{c17b16s『c18c19Ａ　ｄｒｏｐ　ｏｆr　ｈｅｒ　ｔｅａｒｓ．c17b16』rr　ＳＥＬＦＩＳＨr　　　　ＧＥＮＥ　Ｒ　様r　　　　　　コピー１６Ｐek}",
    (int)"{c17b16　雫の太田香奈子さんメイrンの本です。ファン必見のrＲ賀さんの個人誌だっ！r　本編ではカワイソーだっrた太田さん。そんな彼女へrの愛に満ちた一冊だよ。k}",
    (int)"{c17b16　本編のその後を描いた漫r画や、イラスト、コラムなrど、太田さんで充実！r　みずぴーと太田さんの友r情が泣けちゃう！k}",
    (int)"{c17b16s◇ｅ－ｍａｉｌrr　ｒｇａ＠ｔ３．ｒｉｍ．r　ｏｒ．ｊｐek}",
    (int)"{c17b16s◇ＵＲＬrr　ｈｔｔｐ：／／ｗｗｗ．r　ｔ３．ｒｉｍ．ｏｒ．ｊr　ｐ／～ｒｇａ／ek}",
    (int)"{c17b16s『c18c19きずあとc17b16』rr　ＳＥＬＦＩＳＨr　　　　ＧＥＮＥ　Ｒ　様r　　　　　　　コピー８Ｐek}",
    (int)"{c17b16　Ｒ賀さんの痕本第一弾だrぁ！！内容は楓ちゃんと初r音ちゃんのかわいいイラスrト＆楓ちゃんとのラブラブrストーリー漫画。k}",
    (int)"{c17b16　読ん出てちょっと照れくrさいけど、「愛してるよ」rなーんてあたしも言われてrみたいなぁ。k}",
    (int)"{c17b16s◇ｅ－ｍａｉｌrr　ｒｇａ＠ｔ３．ｒｉｍ．r　ｏｒ．ｊｐek}",
    (int)"{c17b16s◇ＵＲＬrr　ｈｔｔｐ：／／ｗｗｗ．r　ｔ３．ｒｉｍ．ｏｒ．ｊr　ｐ／～ｒｇａ／ek}",
    (int)"{c17b16s『c18c19”ＫＩＺＵＡＴＯ”　　　ｆｕｎ　ｂｏｏｋc17b16』rr　ＳＥＬＦＩＳＨr　　　　ＧＥＮＥ　Ｒ　様r　　　　　　　コピー６Ｐek}",
    (int)"{c17b16　こちらは、痕本第二弾、r梓お姉ちゃんメインの本なrの。今回もラブラブーな感rじで、梓ファン必見のこのr一冊！！k}",
    (int)"{c17b16s◇ｅ－ｍａｉｌrr　ｒｇａ＠ｔ３．ｒｉｍ．r　ｏｒ．ｊｐek}",
    (int)"{c17b16s◇ＵＲＬrr　ｈｔｔｐ：／／ｗｗｗ．r　ｔ３．ｒｉｍ．ｏｒ．ｊr　ｐ／～ｒｇａ／ek}",
    (int)"{c17b16s『c18c19雨月不敗マスター痕c17b16』rr　　優希Ｍ．Ｋ．Ｃ．　様r　　　　　　コピー１０Ｐek}",
    (int)"{c17b16　痕本だよ～。r　痕マスターならではの鋭rいボケがキラリと光る、とrってもチョベリグな作品なrのだぁ。k}",
    (int)"{c17b16s『c18c19肉じゃがc17b16』rr　　　ホフらんち戦線　様r　　　　オフセット２４Ｐek}",
    (int)"{c17b16　総勢１０人による、とっrてもゴージャスな痕イラスrト集だぁ！k}",
    (int)"{c17b16　みんさんそれぞれの痕フrリートークもあってとってrも、とっても、トーテムポrール。r　gt600・・・ま、t0まぁとにかくr見るべし。k}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}",
    (int)"{}"
};

// GLOBAL 0x43FC10
char *g_date_buf[1] = {
    "{}　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　"
};

// GLOBAL 0x43FC14
char *g_date_format[149] = {
    "{c17b16　今日は%!02d月%!02d日。r　%!02d時%!02d分だよ。k}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{c17b16　もう日付が変わってるよ。r　ではでは、メニューを選r択してちょ。k}",
    "{c17b16　おばんどすぅ！r　ＤＯＳどすぅ！r　今はＷＩＮどぉーす！r　・・・メニューを選んでrちょうだい。k}",
    "{c17b16　ふぁぁぁ～、眠い・・・。r　こんな遅くどーしたの？r　もう寝るね。k}",
    "{c17b16　Ｚｚｚ・・・むにゃ～。r　えっ・・３時・・・・。r　じゃ～おやつ食べ・・・r・・・・むにゃ、むにゃ。k}",
    "{c17b16　Ｚｚｚ・・・むにゃ、むrにゃ・・・k}",
    "{c17b16　う～ん、眠いよ～。r　もっと寝たいよ～。r　こんな朝早くから、ご苦r労さまですぅ・・・ふぁ～。r　それじぁメニューを選んr・・・で・・・Ｚｚｚk}",
    "{c17b16　おっはよーっ！r　今から一緒にジョギングrする？r　え、メニューを選ぶの？k}",
    "{c17b16　グッドモーニング！r　寝ぐせ直した？r　それじぁ今日も１日、元r気にいってみよ～！k}",
    "{c17b16　おはよう。r　もう朝ごはん食べた？r　朝のメニューは、やっぱrりみそ汁にご飯だよね。k}",
    "{c17b16　ハロー！r　今日もゴキゲン？r　それじゃ、今日は何をしrて遊ぶ？k}",
    "{c17b16　やっＰ～ぃ！r　なんかブルマーがきついrなぁ・・・。r　あっ、メニューを選んでrね。k}",
    "{c17b16　もうすぐお昼だ。おなかrすいたね。r　今日のメニューは何だろrう？k}",
    "{c17b16　こんち！r　お昼休みはウキウキ、ウrォッチングだよね～。r　それじゃ～お兄さん、どrれを選ぶんだい？k}",
    "{c17b16　こんにちは。r　お好きな項目をお選び下rさいませ。k}",
    "{c17b16　アンニョンハセヨ！r　あたしは今、自家製キムrチに夢中だ！r　・・・全然関係ないけど、rメニューを選んでね。k}",
    "{c17b16　わーい。r　おやつ何かなぁ～？r　メニュー何かなぁ～？k}",
    "{c17b16　ナマステ～！r　ゴミ捨て～！r　なんじゃそりゃ～！！r　それじゃメニューを選んrでね。k}",
    "{c17b16　やぁ、あたし新城沙織。r　さおりんって呼んでね。r　んじゃ、メニューを選rんでね。k}",
    "{c17b16　サオリゴー！！r　隊長、今日の作戦は！？k}",
    "{c17b16　おっす！　おらサオリ！r　今度の敵は、すげ～強ぇr～ぞ！r　それじゃ、メニューを選rんでくださいな。k}",
    "{c17b16　ご主人様、お呼びでしょrうか？r　何なりとお申しつけくだrさいな。k}",
    "{c17b16　Ｈｅｙ　Ｙｏｕ！r　Ｐｒｅａｓｅ　Ｓｅｌ－rｅｃｔ　Ｍｅｎｕ．k}",
    "{c17b16　こんばんわ～。r　もう、良い子は寝る時間rですよ～・・・って、１８r歳未満の人は『さおりんとrいっしょ！』は遊べないんrだよね。k}",
    "{c17b16　それじゃ、メニューを選rんでね。k}",
    "{c17b16　おやすみなさい。r　えっ？r　夜はまだまだこれからだrって？r　旦那～これから何して遊rびやす？k}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{c17b16　はっぴぃ、にゅーいや～、r今年もヨロシクッ！k}",
    "{c17b16　１１０番の日。r　日本の平和を守るのだぁ。k}",
    "{c17b16　今日は成人の日だよ。r　成人式バンザーイ！！k}",
    "{c17b16　今日は日本最低気温の日rなんだって。r　寒い日は体を動かして暖rまるのが一番よね。r　よ～し、今から外でバレrーの特訓よっ！k}",
    "{c17b16　今日は建国記念日だ！r　日本は、いい国だよねぇ。k}",
    "{c17b16　あの～っ、今日は・・・。r　はいっ、チョコレート。r　みんなにはナ・イ・ショ。k}",
    "{c17b16　今日は世界友情の日。r　そういえば、あたしの友r達ビルは今頃どうしてるのrかなぁ。k}",
    "{c17b16　ポ～ケット～の～中にはrビスケット～が～一つ。k}",
    "{c17b16　今日はビスケットの日。r　織部の日でもありま～す。k}",
    "{c17b16　今日はビキニデー。r　今年の夏はビキニに挑戦rしてみよ～かな～。r　スクール水着はもうヤダrなぁ・・・。k}",
    "{c17b16　お花をあげましょ、ぼんrぼりにぃ～。k}",
    "{c17b16　今日は、ひなまつりだよ。r　よしっ甘酒持ってこい！k}",
    "{c17b16　今日はホワイトデーだよrね。r　チョコをもらった人は、rお返ししなきゃ。k}",
    "{c17b16　今日は春分の日。r　いや～すっかり春だねぇ。k}",
    "{c17b16　ＷＡＲＮＩＮＧ！！r　ＷＡＲＮＩＮＧ！！r　警告、メインシステムにr異常発生。k}",
    "{c17b16　これより３０秒後にシスrテムダウンします。r　２９・２８・２７・・・k}",
    "{c17b16　うっそぴょ～ん！！r　びっくりした～？k}",
    "{c17b16　今日は世界宇宙飛行の日rなんだ。r　あたし、一度でいいからr月に行ってうさぎさんと一r緒にお餅をつきたいな～。k}",
    "{c17b16　今日は発明の日。r　あたしも何かかんがえよr～と。r　え～と・・・・ひらめいrたっ！！k}",
    "{c17b16　ふきふき専用ハンカチ！r　えっ？ダメ？k}",
    "{c17b16　今日はみどりの日。r　自然は大切にしなくちゃ。k}",
    "{c17b16　やっほ～、憲法記念日だrよ。r　憲法改正望む！r　１２月１４日を沙織誕生r記念日として国民の休日に。k}",
    "{c17b16　屋根よ～り～た～か～いr～鯉の～ぼ～り～。k}",
    "{c17b16　今日はこどもの日だ！r　ちまき食べた～い！k}",
    "{c17b16　今日はアイスクリームのr日。r　あたしアイスクリーム、r大好き。r　部活帰りに友達と食べるrアイスは最高よね～。k}",
    "{c17b16　世界禁煙デーですよ～。r　今日一日くらいは、たばrこを我慢しよ～ね。k}",
    "{c17b16　今日は電波の日。r　瑠璃子さんからの電波、rもう届いたかな？k}",
    "{c17b16　その他にも、写真の日、r麦茶の日、ねじの日、氷のr日、チューインガムの日とrか、いろいろあるんだけどr本当はいったいなんの日なrの？k}",
    "{c17b16　今日はボウリングの日みrたい。r　あなたは、ボウリングはr好き？r　私は結構得意なんだぁ。k}",
    "{c17b16　やっほー、今日はＵＦＯrの日なんだって。r　ガチャピンさんに会えるrかな～！？k}",
    "{c17b16　今日は露天風呂の日。r　あたし、露天風呂だ～いr好き。r　え？じじくさい？k}",
    "{c17b16　そんな事ないよ～。r　そ～だ！今度、あたしとr一緒に露天風呂行こ？k}",
    "{c17b16　今日はうどんの日。r　うどんはやっぱり関西風r味よね～。r　あっさりしたダシがとっrてもおいしいんだ。k}",
    "{c17b16　今日は七夕。r　あなたは何をお願いしたrの？r　あたしのお願いはね・・r教えてあ～げない！k}",
    "{c17b16　今日は納豆の日。r　あっ、７月１０日だから、r　７１０でナットウなんだrぁ～。r　納得、ナットク、納豆食rう。k}",
    "{c17b16　う～み～は広い～な～大rきいな～。k}",
    "{c17b16　超マイナーな祝日、海のr日！r　誰か私を海につれてってr～～～！k}",
    "{c17b16　だから、ぱんつの日なんrだって。r　え？今日のあたしのパンrティの色が知りたいの？r　それはね・・・・・・・rひ・み・つ！k}",
    "{c17b16　昨日は８月２日でぱんつrの日で今日は、はちみつのr日なんだって。r　結構、おやじギャグ入っrてるかもね～。k}",
    "{c17b16　終戦記念日。k}",
    "{c17b16　今日はラーメン記念日なrんだって。r　冬場の寒い時に食べる屋r台のラーメンは最高だよねr・・・今は夏だけど。k}",
    "{c17b16　夏場は、やっぱり自家製rキムチをタップリ入れてピrリ辛ラーメンだ！k}",
    "{c17b16　あっ、今日は宝くじの日rだ。r　こうしちゃ、いらんない、r買いにいかなきゃ～。r　めざせ夢の１億円！！k}",
    "{c17b16　敬老の日だよっ！r　おじーちゃん、おばーちrゃんを大切にねっ。k}",
    "{c17b16　かいわれ大根に焼き肉をr巻いて食べるとおいしいんrだよね～。r　今日はかいわれ大根の日。r　焼き肉の日じゃないよ。k}",
    "{c17b16　今日は秋分の日。r　はぁ～、秋ってたそがれrちゃう。k}",
    "{c17b16　おっしゃ～っ！今日は体r育の日だ！r　スポーツしなきゃ。r　ひ～の～た～ま～、スパrーイクッ！k}",
    "{c17b16　う～さぎ、うさぎ～、なrに見て跳ねるぅ～。k}",
    "{c17b16　・・・月にかわって、おrしおきよ～！k}",
    "{c17b16　今日は新聞広告の日。r　そんでもってリサイクルrの日でもある。r　古新聞や古雑誌はまとめrてリサイクル。r　資源は大切に。k}",
    "{c17b16　今日は、ハロウィン。r　仮装パーティーしよ～。r　お菓子くれなきゃ、いたrずらしちゃうぞ。k}",
    "{c17b16　にいちゃん！ええ、体しrてんな～。自衛隊入らへんrか～？k}",
    "{c17b16　・・・今日は自衛隊記念r日。r　その他にも、紅茶の日、r全国すしの日、家具の日とrかまだまだあるんだよ。k}",
    "{c17b16　文化の日だ。r　文化を重んじよぅ。デカrルチャー！k}",
    "{c17b16　今日はピーナッツの日。r　食べ過ぎの鼻血には注意rだよね。r　その他にも、電池の日、r西陣の日、鮭の日、ジュエrリーデーでもあるのよ。k}",
    "{c17b16　今日は勤労感謝の日。r　働くおじさん、おばさん、r　おにーさん、おねーさんrに、センキュー！モンテスrキュー！k}",
    "{c17b16　今日は一年で一番おめでrたい日だ。r　なんと、あたしの誕生日rなのだ！r　ところでいくつになったrんだろ？k}",
    "{c17b16　やっほ～、さおりだよ。r　ところであしたのご予定rは？r　・・・あいてるとうれしrーな。k}",
    "{c17b16　き～よ～し、こ～のよ～rるぅ～。k}",
    "{c17b16　今日はクリスマスイブだrね。r　メリークリスマス！！r　乾杯しよっか？k}",
    "{c17b16　ジングルベ～ル、ジングrルベ～ル、鈴が鳴るぅ～。k}",
    "{c17b16　メリークリスマ～ス！r　さっ、売れ残ったケーキrを買いに行こうっ！k}",
    "{c17b16　も～、い～くつ寝～る～rと～お正月～。k}",
    "{c17b16　今日は、大掃除でもしよr～かな？k}",
    "{c17b16　も～、い～くつ寝～る～rと～お正月～。k}",
    "{c17b16　今年もそろそろおしまいrだね。r　なんだか、寂しいね。k}",
    "{c17b16　ゆく年、くる年、おおみrそか。r　今年も一年ありがとねっ、r来年もリーフをヨロシクおr願いしま～す。チュッ！！k}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{c17b16　おまけシナリオのこぉ～rなぁ～！r　イエ～イッ！k}",
    "{c17b16　この「さおりんと一緒」rには、なんとビジュアルノrベルのおまけシナリオがつrいているのだぁ！k}",
    "{c17b16　あの作品のあのキャラクrターが再登場！r　どんなお話かは見てのおr楽しみ！r　起動方法はこのコーナーrの操作説明の中を見てね。k}",
    "{c17b16　ぼつ企画のコーナー。r　このコーナーでは、開発rなかばで、お蔵入りしてしrてしまったかわいそうな企r画の資料をどーんと大公開rしちゃいま～す。k}",
    "{c17b16　まずはフィルスノーン２。r　実はね、開発は３％位進rんでたのよ。r　そんでもって一時、雑誌r発売日リストなどに未定でr載っていたんだ。k}",
    "{c17b16　でもね、そんな時、リーrフに企画・脚本の高橋さんrが入社し、急きょビジュアrルノベルを作る事になったrの。k}",
    "{c17b16　でね、この企画は中止とrいう事になっちゃった訳。r　そんな事で、期待してたr人すみませ～ん。k}",
    "{c17b16　それからね、今度のビジrュアル・ノベル第３弾は、rなんと最初はファンタジーrノベルにする予定だったんrだよぉ！k}",
    "{c17b16　魔法や魔物などが存在すrる世界で、その中で生きるr主人公がリアルに描かれるrはずだったみたいなんだけrど、いつの間にやら消滅。r　南無～。k}",
    "{c17b16　だからね、お願い。r『フィルス２』r『ノベル３』r　ぜひぜひ見てね。k}",
    "{c17b16　さぁ～て、皆さんお待ちrかね！r　リーフ・ブランド最新作r発表のコーナ～！k}",
    "{c17b16　次回リーフがお届けするr最新作はビジュアルノベルrシリーズの第３弾だっ。k}",
    "{c17b16　今回は『雫』と同様、まrたまた学園が舞台なの。r　そこでいったいどんな恐rろしい事件が…。k}",
    "{c17b16　えっ！？r　今回はそういうのじゃなrいって？r　女の子の恋愛をメインにrしたマルチストーリー？k}",
    "{c17b16　…うーん、前作、前々作rからじゃちょっと想像できrないけど、ま、それはそれ。k}",
    "{c17b16　あたしたちの産みの親でrあるリーフだもん、きっとr面白いのを作ってくれるにr決まってるよねっ！k}",
    "{c17b16　今回はメインヒロインのr数もぐっと増えて、いっきrに８人に！r　それぞれに、いったいどrんなストーリーが繰り広げrられるのか！？k}",
    "{c17b16　うう～ん、楽しみぃ！k}",
    "{c17b16　リーフ・ビジュアルノベrルシリーズ第３弾は、来年r登場予定だよ！r　乞うご期待っ！k}",
    "{}",
    "{c17b16　神岸（かみぎし）あかり。r　１６歳。r　主人公の幼なじみ。k}",
    "{c17b16　宮内レミィ。r　１６歳。r　外国人の同級生。k}",
    "{c17b16　マルチ。r　？歳。r　某電機メーカー製の試作rロボット。k}",
    "{c17b16　松原葵（あおい）。r　１５歳。r　格闘家を目指す後輩。k}",
    "{c17b16　保科（ほしな）智子。r　１６歳。r　クラスの委員長。k}",
    "{c17b16　長岡志保（しほ）。r　１６歳。r　主人公の親しい女友達。k}",
    "{c17b16　姫川琴音（ことね）。r　１５歳。r　不思議な力を持つ後輩。k}",
    "{c17b16　来栖川（くるすがわ）芹r香（せりか）。r　１７歳。r　ちょっぴり変な先輩。k}",
    "{}",
    "{}"
};

// GLOBAL 0x43FE68
char *g_gallery_text[40] = {
    "{sc17b16『初音ちゃん』rrrrrrr　　　　　なかつがわ　様}",
    "{sc17b16『みずぴー』rrrrrrr　　　　　なかつがわ　様}",
    "{sc17b16『柏木　梓』rrrrrrr　　　　　　　ＸＱＳ　様}",
    "{sc17b16『柏木姉妹』rrrrrrr　　　　たもりただぢ　様}",
    "{sc17b16『瑞穂』rrrrrrr　　　　たもりただぢ　様}",
    "{sc17b16『さおりん』rrrrrrr　　　　たもりただぢ　様}",
    "{sc17b16『るりるり』rrrrrrr　　　　たもりただぢ　様}",
    "{sc17b16『鬼の血　－梓－』rrrrrrr　　　　　破壊のひと　様}",
    "{sc17b16『火の玉サァーブッ！』rrrrrrr　　　　　破壊のひと　様}",
    "{sc17b16『秋色』rrrrrrr　　　　　　　　紫雫　様}",
    "{sc17b16『楓』rrrrrrr　　　　　鈴姫　果林　様}",
    "{sc17b16『猫。猫。猫。』rrrrrrr　　ＦＥＹ．ＴＡＳ！　様}",
    "{sc17b16『梓ちゃん』rrrrrrr　　　　　　　夏の野　様}",
    "{sc17b16『絆』rrrrrrr　　　埼玉県　大久保　様}",
    "{sc17b16『痕』rrrrrrr　　　　東京都　村川　様}",
    "{sc17b16『凄いよ！るりこさん』rrrrrrr　　　　　　　謎の人　様}",
    "{sc17b16『蒼穹の月』rrrrrrr　　ＦＥＹ．ＴＡＳ！　様}",
    "{sc17b16『痕』rrrrrrr　　　　福岡県　衣土　様}",
    "{sc17b16『沙織　セーラー夏服』rrrrrrr　　　　　　長瀬少佐　様}",
    "{sc17b16『すてねこ』rrrrrrr　　　　　　ろでます　様}",
    "{sc17b16『瑠璃子』rrrrrrr　　　　静岡県　匿名希望}",
    "{sc17b16『さおりん』rrrrrrr　　　　　　　聖少女　様}",
    "{sc17b16『どーぞあまえなさい』rrrrrrr　　　　　破壊のひと　様}",
    "{sc17b16『誰が何と言おうと　　　r　　　　　　猫は正しい』rrrrrr　　ＦＥＹ．ＴＡＳ！　様}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{sc17b16rrrrrrr　　　　　　神岸　あかり}",
    "{sc17b16rrrrrrr　　　　　　宮内　レミィ}",
    "{sc17b16rrrrrrr　　　　　　　　　マルチ}",
    "{sc17b16rrrrrrr　　　　　　　　松原　葵}",
    "{sc17b16rrrrrrr　　　　　　　保科　智子}",
    "{sc17b16rrrrrrr　　　　　　　長岡　志保}",
    "{sc17b16rrrrrrr　　　　　　　姫川　琴音}",
    "{sc17b16rrrrrrr　　　　　　来栖川　芹香}",
    "{}",
    "{}"
};

// GLOBAL 0x43FF08
char *g_cd_text[50] = {
    "{sc17b16雫より　　　　　　＃０１rf32オープニングrf24　　　　　作曲　下川直哉rf20r　シナリオが精神系のネタと言rうこともあり、あえて退屈、単r調なのりで作ってみました。r　最終的に「雫」は、アルペジrオがイメージとなったので私は、rほっとしました。r}",
    "{sc17b16雫より　　　　　　＃０２rf32授業中rf24　　　　　作曲　折戸伸治rf20r　「雫」で最初に書いた曲がコrレでした。r　シナリオ担当が、曲の監修もr兼ねてまして、指定が漠然としrすぎで、なかなかイメージをつrかむのに、色々と苦労しました。r　で、この曲が出来上がった時rに、開発の連中に聞かせると…r　「か＊い＊ちのスキーのシーrンみたいや…」といわれました。r}",
    "{sc17b16雫より　　　　　　＃０３rf32精神世界rf24　　　　　作曲　石川真也rf20r　「こんな曲にして」というサrンプル曲を聞かせてもらい、そrの曲がテクノ系で淡々とストリrングスが鳴ってる曲だったので、rテクノじゃないけど同じようにrしてみました。r　最初は「こんな曲で良いのかr？」なんて思ったけど場面にはrめてみると結構いけてますね。r　あっさり完成した曲です。r}",
    "{sc17b16雫より　　　　　　＃０４rf32狂気rf24　　　　　作曲　折戸伸治rf20r　曲単体で聞くと、かなりつまrらない曲ですが、画面に合わすrとそれなりに合ってたので、助rかりました。r　んー、画面の効果って偉大やrね（笑）r}",
    "{sc17b16雫より　　　　　　＃０５rf32学園生活rf24　　　　　作曲　石川真也rf20r　この曲は指定が「暗めだけどrそんなに暗くもなく、明るくもrなく」と言う事で凄く悩みましrた。r　でも結構暗い曲が出来上がっrちゃいました～（笑）r　雫の自分自信の曲では一番気rに入ってます。r}",
    "{sc17b16雫より　　　　　　＃０６rf32瑠璃子rf24　　　　　作曲　折戸伸治rf20r　アンケートハガキやネットでrの書き込みを見る限りでは、どrうやらこの曲が一番人気があるrみたいですね。r　本編の瑠璃子のキャラクターr性が強いからでしょうかねぇ…r　曲自体は単純明快、ピアノとrベースとドラムだけです（笑）r}",
    "{sc17b16雫より　　　　　　＃０７rf32瑞穂rf24　　　　　作曲　下川直哉rf20r　実はこの曲は、雫のために作rったのではなく、元々私の趣味rで時間をかけて作った３年も昔rの曲だったのですがみんなの意r見で瑞穂にぴったりのイメージrだと言うことで使った曲です。r}",
    "{sc17b16雫より　　　　　　＃０８rf32沙織rf24　　　　　作曲　石川真也rf20r　う～ん、失敗だったかな。r　指定は「明るく元気な感じ」rと言う事だったのですが…明るrくしすぎちゃいました～（笑）r浮いてますね。r　この曲は、完成させるのに時r間がかかりました。r}",
    "{sc17b16雫より　　　　　　＃０９rf32叔父さんrf24　　　　　作曲　下川直哉rf20r　指定がレトロナ感じでクラブrで流れるような乗りと言うことrだったので、自分では苦手な濁rり系のコードを入れて作ってみrたんですけど、なかなかうまくr行きませんでした。r}",
    "{sc17b16雫より　　　　　　＃１０rf32推理・憶測rf24　　　　　作曲　折戸伸治rf20r　かなり手抜きです（汗）r　でも実はこの曲が一番ボツ回r数多かったりして…r}",
    "{sc17b16雫より　　　　　　＃１１rf32調査rf24　　　　　作曲　下川直哉rf20r　ホラーシーンには欠かせないrやばい曲です。r　２時間ぐらいで出来ました。r}",
    "{sc17b16雫より　　　　　　＃１２rf32Ｈシーン２rf24　　　　　作曲　折戸伸治rf20r　「雫」は、曲指定が「切ないr」というのが多かったので、どrうしても似たような感じになっrてしまいました。r　取りあえず、ディレイ掛けて、rごまかしてと…r}",
    "{sc17b16雫より　　　　　　＃１３rf32Ｈシーン１rf24　　　　　作曲　折戸伸治rf20r　自分の中では、一番嫌いな曲rです（爆）r　さっと、次の曲いっちゃってrくださ～い（笑）r}",
    "{sc17b16雫より　　　　　　＃１４rf32捜索rf24　　　　　作曲　折戸伸治rf20r　自分的には、こういうノリのr曲を書く方が好きです。r　本編では夜中の学校を捜索しrているシーンで、多少緊迫してrるシーンなのですが…これはこrれで面白いと思います。r}",
    "{sc17b16雫より　　　　　　＃１５rf32敵rf24　　　　　作曲　折戸伸治rf20r　ダークで黒幕登場みたいなイrメージで作りました。r}",
    "{sc17b16雫より　　　　　　＃１６rf32バトルrf24　　　　　作曲　折戸伸治rf20r　「やっとノリノリな曲が書けrる～」とか思ったのを覚えてまrす（笑）r　オマケのベースソロもどきをrつけて、他の曲より多少長くなrっています（笑）r　個人的にはサクっとできた方rなので気に入ってます。r}",
    "{sc17b16雫より　　　　　　＃１７rf32回想rf24　　　　　作曲　折戸伸治rf20r　８小節ループと短い曲ですが、rその割には苦労しました。r}",
    "{sc17b16雫より　　　　　　＃１８rf32オルゴールrf24　　　　　作曲　折戸伸治rf20r　開発の人間にフレーズが……rＢ＊クサイなぁ～と言われましrた（爆）r}",
    "{sc17b16雫より　　　　　　＃１９rf32バッドエンドrf24　　　　　作曲　下川直哉rf20r　オープニングとおなじフレーrズを用いて後半に脱力感のあるrよう肉付けしていきました。r}",
    "{sc17b16雫より　　　　　　＃２０rf32ハッピーエンドrf24　　　　　作曲　下川直哉rf20r　「雫」のハッピーエンドは、rあか抜けたストーリーじゃないrため、しぶめだったらいいと言rわれたので、自分の趣味を表にr出して作ったので結構楽しかっrたですね。r}",
    "{sc17b16雫より　　　　　　＃２１rf32トゥルーエンドrf24　　　　　作曲　折戸伸治rf20r　オルゴールから、音が重なっrていって盛り上がっていく…とrいうお約束パターンで作りましrた（笑）r　スタッフロールに合わせないrといけないので、どうやって曲rを長くしようかと四苦八苦しまrした。r}",
    "{sc17b16痕より　　　　　　＃２２rf32寝覚月rf24　　　　　作曲　石川真也rf20r　この曲、オープニングの四姉r妹がスクロールするタイミングrと偶然、ばっちり合いました。r　鬼の力が目覚める時の曲の使rい方がきまってますね。r}",
    "{sc17b16痕より　　　　　　＃２３rf32見えない月rf24　　　　　作曲　石川真也rf20r　全体の３０％、この曲が鳴っrてますね。r　特に柳川のシナリオなんてずrっとこの曲だしね。r　いかにも嫌われそうな曲ですrよね（笑）r}",
    "{sc17b16痕より　　　　　　＃２４rf32千鶴rf24　　　　　作曲　中上和英rf20r　曲指定が「やさしく穏やかなr感じ」だったんで、のーんびりrした曲を作ってたら…長い！r　こりゃ～千鶴さんには長くしrゃべってもらわないと（笑）r　な～んか、あんまし面白い曲rぢゃないので、聴いてたら寝てrしまいそう…。r　もしかして不眠症の方にイイrかも知れません。r}",
    "{sc17b16痕より　　　　　　＃２５rf32梓rf24　　　　　作曲　石川真也rf20r　「痕」で一番最初に作り始めrた曲です。r　前半は「よ～し、頑張って良rい曲かくぞ～」って意気込みでr作ってましたが後半になって疲rれが出てきた曲です（笑）r　ちょっと、トロピカルな感じrがしますね。r}",
    "{sc17b16痕より　　　　　　＃２６rf32楓rf24　　　　　作曲　下川直哉rf20r　この曲には、かなり苦い思いr出があります。r　今となっては、イメージにあrった曲として通用していますが、r開発中は楓というキャラが私自r信はっきりと分からなかった為、rあかぬけた曲書いたりと数回リrテイクをされ、ようやく完成しrた曲です。r}",
    "{sc17b16痕より　　　　　　＃２７rf32初音rf24　　　　　作曲　下川直哉rf20r　初音というキャラデザを見たrときに妙にランドセルが頭に残rり可愛く暖かい感じの曲調だとr思い以前にイントロ部分をメモr書きした部分を引っ張り仕上げrてみました。r}",
    "{sc17b16痕より　　　　　　＃２８rf32ためいきrf24　　　　　作曲　中上和英rf20r「なんか、日常のシーンって合rう曲ないわー」ってなわけで、r僕が勝手になんとな～く作ってrいたピアノ曲を日常で使ってもrらう事になりました。r　ぼくはピアノの弾き語りなんrて出来ませんので、右手で弾いrた方がいい音が左手のパートにr入ってたりしてますが、見逃しrてやってください。（笑）r}",
    "{sc17b16痕より　　　　　　＃２９rf32ＵＫＩＵＫＩ気分rf24　　　　　作曲　石川真也rf20r　最初は、この曲「初音」のテrーマ曲のつもりでかいてました。r　でも、こっちの方が合うと言rう事で変わりました。r　いかにも歌が入りそうな曲でrすね。r}",
    "{sc17b16痕より　　　　　　＃３０rf32光の粒rf24　　　　　作曲　下川直哉rf20r　この曲に関しては、まずあるr部分でエンディングとおなじフrレーズを使っています。r　これは単なる手抜きかも知れrません（笑）r　この手の悲しめの曲は私が得r意としている部分なので苦労はrしてまませんが、気に入っていrます。r}",
    "{sc17b16痕より　　　　　　＃３１rf32長瀬刑事rf24　　　　　作曲　下川直哉rf20r　この曲は中上くんとの共同アrレンジで私自信は、大変満足のr行く作品だと思っています。r　特にテンション部分に力を入rれたんですがあまり人気が出まrせんでした。r}",
    "{sc17b16痕より　　　　　　＃３２rf32日のあたる場所rf24　　　　　作曲　下川直哉rf20r　曲自体に問題点はなかったのrですが最後の最後までしっくりrくるメロディの音色に巡り会えrず残念です。r}",
    "{sc17b16痕より　　　　　　＃３３rf32夏の追憶rf24　　　　　作曲　石川真也rf20r　今回、僕自身の曲の中で一番r気に入ってます。r　頭の中にフレーズが出てきたrので忘れないうちに打ち込んだr曲です。r　頭の中でスラスラとフレーズrが出てくる時はだいたい今までr聞いた事がある曲のパクリっぽrいのが多いので、この曲もやばrいのかな？（笑）r}",
    "{sc17b16痕より　　　　　　＃３４rf32スト３rf24　　　　　作曲　石川真也rf20r　この曲は「あ＊か１＊０％」rの影響ですね（笑）r　最初は「鬼神楽」をスト３にr使い回すと言う事だったのですrが僕が格闘物の曲が無性にかきrたくなったので作りました。r　あ～あ、アクションゲーの曲rかきたいな～。r　「雀鬼２」みたいなのも作りrたいな～…絶対に出ないけど。r}",
    "{sc17b16痕より　　　　　　＃３５rf32鬼の伝説rf24　　　　　作曲　下川直哉rf20r　悲しいことにゲーム中にほんrの少ししか流れません。r　「痕」の中では、イメージのr飛んだ物となりましたが・・・rそれは企画の高橋くんに言ってr下さい。r　参考曲に聞かされたのが＊＊rライ＊ピリッツのＣＤだとしかrたないと思うのですが？r}",
    "{sc17b16痕より　　　　　　＃３６rf32もう一人の自分rf24　　　　　作曲　下川直哉rf20r　なにも言うことがありません。r　私が今回一番外した曲とだけr言っておきます。r}",
    "{sc17b16痕より　　　　　　＃３７rf32迷妄rf24　　　　　作曲　石川真也rf20r　今度のノベルは今、流行の恋r愛物を取り入れた感じになるそrうです。r　念願のウキウキ系な曲をたくrさんかけると言う事で頑張るぞ。r}",
    "{sc17b16痕より　　　　　　＃３８rf32醒めない夢rf24　　　　　作曲　下川直哉rf20r　かなり苦労しました。r　今回私が担当した曲の中で、rもっともリテイクの多い部分でrした。r　とにかく企画マンのチェックrが厳しくて・・・はぁ。r}",
    "{sc17b16痕より　　　　　　＃３９rf32見えざる敵rf24　　　　　作曲　下川直哉rf20r　聞いたままのダーク路線にあrりがちな恐怖ＢＧＭです。r　映画っポイのりで行きたかっrたのですが失敗しました。r}",
    "{sc17b16痕より　　　　　　＃４０rf32鬼神楽rf24　　　　　作曲　石川真也rf20r　「和風を入れて」という指定rがあったのは、僕の曲の中ではr「寝覚月」とこの曲です。r}",
    "{sc17b16痕より　　　　　　＃４１rf32夜の風rf24　　　　　作曲　高橋龍也rf20r　千鶴ストーリーのラストに使rう曲のイメージが微妙で、それrがなかなかＤＯＺＡ氏に伝わりrませんでした。r　どういうイメージなのかを、r脚本家の僕が稚拙にキーボードrで弾いた曲を、彼はそのまま使r用してしまったのでした。r}",
    "{sc17b16痕より　　　　　　＃４２rf32つつまれてrf24　　　　　作曲　下川直哉rf20r　このあたりはアップ前に作っrたのでどうも記憶があいまいでr・・・それだけインパクトのなrい曲ってことですかね。r}",
    "{sc17b16痕より　　　　　　＃４３rf32やすらぎrf24　　　　　作曲　石川真也rf20r　最近の１８禁ゲーは音楽もレrベルが高くなってきましたね。r　よ～し、負けてられない。r　修行するぞ！修行するぞ～！r　あ、でもその前にゲーセンにr行ってバ＊チャロ＊で対戦だ～。r}",
    "{sc17b16痕より　　　　　　＃４４rf32それは・・・現実rf24　　　　　作曲　下川直哉rf20r　田舎町のイメージと脱力感をrテーマに自分で作って行きましrた。r　メロディラインに田舎節がうrまく乗ってよかったと思います。r　ゲームでは、悪い場合にかかrる曲なので、気持ちは伝わるとr思います。r}",
    "{sc17b16痕より　　　　　　＃４５rf32終わりそして始まりrf24　　　　　作曲　下川直哉rf20r　今回、私自信が一番力を入れrた曲で、この曲を作るのに２週r間以上かかってしまったというr曲なんですが、それなりにいいr出来上がりになってる思います。r　特に幸せにはなれるんじゃなrいかなと・・・。r}",
    "{sc17b16痕より　　　　　　＃４６rf32まだ癒えぬ痕rf24　　　　　作曲　中上和英rf20r　「一番いい曲」…えー！そんrな曲指定あり？でも、新人にそrんな大事な曲を任せてくれたのrで感謝しなければ！r　よーく見ると、曲指定の横にr「和」のマークが…。r　辛うじてＡメロが和風ぽい音r色なので勘弁してください(笑)r　後半「○×サスペンス劇場」r調に…う～ん、事件解決！r}",
    "{}",
    "{}",
    "{}",
    "{}"
};

// GLOBAL 0x44197C
unsigned char t_44197C[104] = {
    123, 99, 49, 55, 98, 49, 54, 129, 64, 145, 186, 130, 205, 130, 184, 130, 234, 130, 204, 151,
    109, 138, 217, 130, 201, 145, 131, 130, 173, 130, 164, 114, 130, 86, 144, 108, 130, 204, 143, 151,
    130, 204, 142, 113, 131, 130, 131, 147, 131, 88, 131, 94, 129, 91, 130, 189, 114, 130, 191, 130,
    198, 150, 131, 144, 157, 143, 159, 149, 137, 129, 73, 114, 129, 64, 134, 162, 134, 162, 130, 193,
    130, 196, 130, 162, 130, 164, 147, 224, 151, 101, 130, 200, 130, 241, 130, 190, 129, 66, 107, 125,
    0, 0, 0, 0
};

/* ---- card_text ---- */
// PIECE 0x450558

// GLOBAL 0x450558
int g_card_layer[2] = {
    0, 1
};

// GLOBAL 0x450560
int g_card_layer_w[2] = {
    160, 500
};

// GLOBAL 0x450568
int g_card_layer_h[2] = {
    70, 100
};

// GLOBAL 0x450570
int g_card_layer_x[2] = {
    300, 75
};

// GLOBAL 0x450578
int g_card_layer_y[2] = {
    40, 320
};

// GLOBAL 0x450580
char *g_card_talk_text[60] = {
    "{c71b70　帰ったら、一緒にトランプで神経衰弱するrって約束だったよね？k}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{c71b70　えへへ・・・やったぁ。r　わたしね、昔から文章の意味とか内容とかrはすぐに忘れちゃうんだけど、物の色とか形rとかは、けっこう簡単に覚えちゃうんだ。k}",
    "{c71b70　わたしね、基本の頭がよくないから、あんrまり長い時間は覚えてられないんだ。r　でも次は負けないからね。k}",
    "{c71b70　わたしの勝ちだよ。k}",
    "{c71b70　えへへ、ラッキーで勝っちゃった！k}",
    "{c71b70　わたしって神経衰弱は得意なの。k}",
    "{c71b70　引き分けだね。k}",
    "{c71b70　あっ、でも引き分けだよ。r　ドキドキしちゃった。k}",
    "{}",
    "{}",
    "{}",
    "{c71b70　神経衰弱って記憶力と運の勝負なんだよね。k}",
    "{c71b70　恨みっこなしね。k}",
    "{c71b70　あ、なんか目が真剣・・・。k}",
    "{c71b70　え、えっと、まだこれからだよね。k}",
    "{c71b70　う～ん、なんか負けるような気が・・・。k}",
    "{c71b70　よく、くっといたからね。k}",
    "{c71b70　なんだか、だんだん強くなってきたね。k}",
    "{}",
    "{}",
    "{}",
    "{c71b70　お兄ちゃん、勝負はこれからだよ。k}",
    "{c71b70　次は負けないんだから。k}",
    "{c71b70　お兄ちゃんが本気出したら勝てないよ。k}",
    "{c71b70　ええぇ～！！r　どうして～。r　すごい記憶力だね。k}",
    "{c71b70　うぅ・・・。k}",
    "{c71b70　も～、お兄ちゃん強いんだから。k}",
    "{c71b70　えへへ、負けちゃった。r　さすがはお兄ちゃんだね。k}",
    "{}",
    "{}",
    "{}",
    "{c71b70　お兄ちゃん、すごい！k}",
    "{c71b70　あ・・・・・。k}",
    "{c71b70　どうして分かるの？k}",
    "{c71b70　えへ。k}",
    "{c71b70　あっ、すごい当っちゃった。k}",
    "{c71b70　ラッキー、ラッキー。k}",
    "{c71b70　うわっ！！r　すご～い。k}",
    "{c71b70　お兄ちゃんって記憶力ってすごいんだね。k}",
    "{c71b70　お兄ちゃんもしかして透視能力があるの？k}",
    "{c71b70　怒っちゃやだよ。k}",
    "{c71b70　えへ。r　今日は何だか運がいいみたい。k}",
    "{c71b70　あっ・・・ごめんなさい。k}",
    "{c71b70　あれ？r　確かここだと思ったのに。k}",
    "{c71b70　あっ！！r　間違えちゃった。k}",
    "{c71b70　おかしいなぁ？k}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{}"
};

// GLOBAL 0x450670
char *g_card_poke_text[22] = {
    "{c71b70　あっ！k}",
    "{c71b70　いたっ！k}",
    "{c71b70　ごめんなさい！k}",
    "{c71b70　あんっ！k}",
    "{c71b70　怒らないでっ！k}",
    "{c71b70　だっ、だって！k}",
    "{c71b70　やめてっ！k}",
    "{c71b70　で、でも！k}",
    "{c71b70　ど、どうしてっ！k}",
    "{c71b70　そ、そんなぁ！k}",
    "{c71b70　あ～んっ！k}",
    "{c71b70　きゃっ！k}",
    "{c71b70　きゃんっ！k}",
    "{c71b70　あうっ！k}",
    "{c71b70　ひどいよぉ～！k}",
    "{c71b70　叩かないでっ！k}",
    "{c71b70　も、もうしません・・・k}",
    "{c71b70　い、いやっ！k}",
    "{c71b70　ぐすっ・・・k}",
    "{c71b70　ひっく・・・k}",
    "{c71b70　いやんっ！k}",
    0
};

// GLOBAL 0x4506C8
int g_card_score_y[2] = {
    0, 48
};

/* ---- input ---- */
// PIECE 0x451234

// GLOBAL 0x451234
int g_show_time = 0;

// GLOBAL 0x451238
int g_in_level = 0;

// GLOBAL 0x45123C
int g_in_held = 0;

// GLOBAL 0x451240
int g_in_trigger[2] = {
    0, 0
};

// GLOBAL 0x451248
int g_in_unused[8] = {
    0, 0, 0, 0, 0, 0, 0, 0
};

// GLOBAL 0x451268
int g_in_up_release = 0;

// GLOBAL 0x45126C
int g_in_down_release = 0;

// GLOBAL 0x451270
int g_in_left_release = 0;

// GLOBAL 0x451274
int g_in_right_release = 0;

// GLOBAL 0x451278
int g_in_cancel_release = 0;

// GLOBAL 0x45127C
int g_in_ok_release[3] = {
    0, 0, 0
};

// GLOBAL 0x451288
int g_in_up_state = 0;

// GLOBAL 0x45128C
int g_in_down_state = 0;

// GLOBAL 0x451290
int g_in_left_state = 0;

// GLOBAL 0x451294
int g_in_right_state = 0;

// GLOBAL 0x451298
int g_in_cancel_state = 0;

// GLOBAL 0x45129C
int g_in_ok_state[8] = {
    0, 0, 0, 0, 255, 255, 255, 0
};

// GLOBAL 0x4512BC
unsigned char g_in_mode[5] = {
    0, 0, 0, 0, 0
};

/* ---- manual ---- */
// PIECE 0x4512E0

// GLOBAL 0x4512E0
char *g_manual_text[30] = {
    "{sc18b19rr　●操作方法c17b16rr　　　すすむ：決定キーを押す。rr　　　もどる：キャンセルキーを押す。rr　　　終わる：最後まで読むと自動的に終了します。}",
    "{sc18b19ビジュアルノベル（おまけシナリオ）の操作説明c17b16１／６rr　■起動方法rr　　●アイコンを登録された方r　　　　スタートメニューの「プログラム」の中の「リr　　　　ーフ」を開き、その中の「おまけ」のアイコンr　　　　を選択して下さい。r　　●アイコンを登録されなっかった方r　　　　インストールしたディレクトリ内のr　　　　「Ｌｖｎｓｘ．ｅｘｅ」を実行してください。r　　※注意r　　　　ビジュアルノベル（おまけシナリオ）は、「さr　　　　おりんと一緒」とは別の独立したゲームになっr　　　　ていますので、「さおりんと一緒」を終了してr　　　　上記の方法で起動しなおしてください。}",
    "{sc18b19ビジュアルノベル（おまけシナリオ）の操作説明c17b16２／６rr　■基本操作rr　　●選択肢を選ぶr　　　　・マウスを移動させるr　　　　・［↑・↓］キーrr　　●決定r　　　　・マウスの左クリックr　　　　・リターンキーrr　　●キャンセルr　　　　・マウスの右クリックr　　　　・［ＥＳＣ］キーrr　　●画面上の文字を消すr　　　　・スペースキーr　　　　　（メインメニューの「文字を消す」と同じ）}",
    "{sc18b19ビジュアルノベル（おまけシナリオ）の操作説明c17b16３／６rr　■タイトルメニューr　　ゲーム起動時、画面に表示されるメニューは次の通r　　りです。rr　　●ゲームを始めるr　　　　ゲームを始めます。使用するしおりを選択したr　　　　のち、開始方法を選択します。rr　　●終了するr　　　　ゲームを終了します。}",
    "{sc18b19ビジュアルノベル（おまけシナリオ）の操作説明c17b16４／６rr　■メインメニューr　　ゲーム中にキャンセルキーを押すことで、メインメr　　ニューを開くことができます。メインメニューにはr　　次の項目があります。rr　　●文字を消すr　　　　画面上の文字を消し、明るい色でビジュアルをr　　　　見ることができます。ＣＧのみをご覧になりたr　　　　いときに使用してください。r　　　　（スペースキーと同じ役割です）rr　　●シナリオ回想r　　　　これまでに通過したシナリオを読むことができr　　　　ます。r　　　　いきなり途中から始めたいときや、重要なことr　　　　を忘れたときに使用してください。}",
    "{sc18b19ビジュアルノベル（おまけシナリオ）の操作説明c17b16５／６rr　　●１つ前の選択肢に戻るr　　　　１つ前の選択肢に戻ることができます。rr　　●ゲーム終了r　　　　現在のゲームを終了してタイトルメニューに戻r　　　　ります。}",
    "{sc18b19ビジュアルノベル（おまけシナリオ）の操作説明c17b16６／６rr　■メニューバーrr　　●画面サイズr　　　　ウィンドウをお好みのサイズに変更できます。rr　　●環境設定r　　　　以下の環境を設定できます。r　　　　・音楽演奏r　　　　　　音楽をＯＮ／ＯＦＦします。r　　　　・ＰＣＭ演奏r　　　　　　ＰＣＭをＯＮ／ＯＦＦします。r　　　　・マウス移動r　　　　　　セレクト時のマウスの移動を制御します。rr　　●終了するr　　　　ウインドウを閉じて終了します。r　　　　　　　　　　　　　　　　　　　　　　おわり}",
    "{}",
    "{}",
    "{}",
    "{sc18b19さおりんと一緒の操作説明c17b16１／６rr　■基本操作rr　　●カーソルの移動r　　　　マウスを移動させるr　　　　［↑・↓・←・→］キーr　　　　［８・２・４・６］キーrr　　●決定r　　　　マウスの左クリックr　　　　［Ｘ］キーr　　　　リターンキーr　　　　スペースキーrr　　●キャンセルr　　　　マウスの右クリックr　　　　［Ｚ］キーr　　　　［ＢＳ］キー}",
    "{sc18b19さおりんと一緒の操作説明c17b16２／６rr　■メニューバーrr　　●さおりんr　　　　・効果音r　　　　　　ＰＣＭをＯＮ／ＯＦＦします。r　　　　・曲r　　　　　　音楽をＯＮ／ＯＦＦします。r　　　　・フォントを変更するr　　　　　　書体を変更します。r　　　　・ウィンドウをデフォルトサイズに戻すr　　　　　　ウィンドウサイズを初期設定に戻します。r　　　　・終了するr　　　　　　終了します。}",
    "{sc18b19さおりんと一緒の操作説明c17b16３／６rr　■おまけデータその１rr　　『さおりんと一緒』のＣＤの中の『ＳＣＲＥＥＮ』r　　というフォルダの中にスクリーンセーバーが入ってr　　います。rr　　●スクリーンセイバーの使用方法r　　　　１．フォルダの中のファイルをハードディスクr　　　　　　へコピーしてください。r　　　　２．コピーしたファイルをマウスで右クリックr　　　　　　してメニューを開いてください。r　　　　３．メニューの中からインストールを選択してr　　　　　　ください。}",
    "{sc18b19さおりんと一緒の操作説明c17b16４／６rr　■おまけデータその２rr　　『さおりんと一緒』のＣＤの中の『ＭＩＤＩ』といr　　うフォルダの中にＭＩＤＩデータが入っています。r　　（ＧＳ音源・標準ＭＩＤＩファイル．ＭＩＤ）}",
    "{sc18b19さおりんと一緒の操作説明c17b16５／６rr　■おまけデータその３rr　　●『さおりんと一緒』のＣＤの中の『ＢＭＰ』といr　　　うフォルダの中にＢＭＰデータが入っています。r　　●『ミニゲーム』で、ある条件を満たすとボーナスr　　　ＣＧが表示されます。r　　　その際『さおりんと一緒』をインストールしたフr　　　ォルダ内に『ＢＯＮＵＳ？．ＢＭＰ』という名前r　　　でＢＭＰデータが作成されます。r　　　壁紙としてご利用下さい。}",
    "{sc18b19さおりんと一緒の操作説明c17b16６／６rr　■起動環境についてrr　　●６４０×４８０のスクリーンサイズr　　　　デフォルトサイズで表示しても画面がひずみますr　　　が、異常ではありません。r　　　　正常表示させたい場合はスクリーンサイズを８０r　　　０×６００以上にしてください。rr　　　　　　　　　　　　　　　　　　　　　　おわり}",
    "{}",
    "{}",
    "{}",
    "{}",
    "{sc18b19生ハムレースの操作説明c17b16１／４rr　■基本操作rr　　●カーソルの移動r　　　　マウスを移動させるr　　　　［↑・↓・←・→］キーr　　　　［８・２・４・６］キーrr　　●決定r　　　　マウスの左クリックr　　　　［Ｘ］キーr　　　　リターンキーr　　　　スペースキーrr　　●キャンセルr　　　　マウスの右クリックr　　　　［Ｚ］キーr　　　　［ＢＳ］キー}",
    "{sc18b19生ハムレースの操作説明c17b16２／４rr　■メニューバーrr　　●生ハムr　　　　・効果音r　　　　　　ＰＣＭをＯＮ／ＯＦＦします。r　　　　・曲r　　　　　　音楽をＯＮ／ＯＦＦします。r　　　　・フォントを変更するr　　　　　　書体を変更します。r　　　　・ウィンドウをデフォルトサイズに戻すr　　　　　　ウィンドウサイズを初期設定に戻します。r　　　　・持ち金を初期化するr　　　　　　持ち金を初期設定に戻します。r　　　　・ボーナスＣＧを見るr　　　　　　ボーナスＣＧを見ます。ただし一度見ていr　　　　　　ないと見ることはできません。}",
    "{sc18b19生ハムレースの操作説明c17b16３／４rr　　　　・ゲームを終了するr　　　　　　終了してメニューに戻ります。}",
    "{sc18b19生ハムレースの操作説明c17b16４／４rr　■遊び方rr　　●ルールr　　　　１着、２着の「生ハム」を予想します。r　　　　予想が当たれば「掛け金×倍率」が払い戻されr　　　　ます。r　　●賭け金を上げるr　　　　オッズ票の希望の場所にカーソルを合わせ決定r　　　　キーを押す。r　　●賭け金を下げるr　　　　オッズ票の希望の場所にカーソルを合わせキャr　　　　ンセルキーを押す。r　　●レーススタートr　　　　レーススタートにカーソルを合わせ決定キーをr　　　　押す。}",
    "{sc18b19神経衰弱の操作説明c17b16１／４rr　■基本操作rr　　●カーソルの移動r　　　　マウスを移動させるr　　　　［↑・↓・←・→］キーr　　　　［８・２・４・６］キーrr　　●決定r　　　　マウスの左クリックr　　　　［Ｘ］キーr　　　　リターンキーr　　　　スペースキーrr　　●キャンセルr　　　　マウスの右クリックr　　　　［Ｚ］キーr　　　　［ＢＳ］キー}",
    "{sc18b19神経衰弱の操作説明c17b16２／４rr　■メニューバーrr　　●初音ちゃんr　　　　・効果音r　　　　　　ＰＣＭをＯＮ／ＯＦＦします。r　　　　・曲r　　　　　　音楽をＯＮ／ＯＦＦします。r　　　　・ポイント制r　　　　　　得点モードを枚数制からポイント制に切りr　　　　　　替えます。r　　　　・フォントを変更するr　　　　　　書体を変更します。r　　　　・ウィンドウをデフォルトサイズに戻すr　　　　　　ウィンドウサイズを初期設定に戻します。r　　　　・ボーナスＣＧを見るr　　　　　　ボーナスＣＧを見ます。ただし一度見ていr　　　　　　ないと見ることはできません。}",
    "{sc18b19神経衰弱の操作説明c17b16３／４rr　　　　・ゲームを終了するr　　　　　　終了してメニューに戻ります。}",
    "{sc18b19神経衰弱の操作説明c17b16４／４rr　■遊び方rr　　●ルールr　　　　初音ちゃんと交互に２枚づつカードをめくり、r　　　　カードの数字がそろえばポイントとなります。r　　　　全てのカードがなくなるとゲーム終了となり、r　　　　ポイントの多い方が勝者です。r　　●カードをめくるr　　　　希望のカードにカーソルを合わせ決定キーを押r　　　　す。rr　　　　　　　　　　　　　　　　　　　　　　おわり}",
    "{}",
    "{}"
};

/* ---- debug ---- */
// PIECE 0x4538E4

// GLOBAL 0x4538E4
int g_shot_no = 0;

/* ---- cd_select ---- */
// PIECE 0x4538F8

// GLOBAL 0x4538F8
int g_glyph_matrix[6] = {
    65536, 0, 0, 65536, 0, 0
};

// GLOBAL 0x453910
int g_cd_left[6] = {
    33, 135, 237, 33, 237, 0
};

// GLOBAL 0x453928
int g_cd_top[6] = {
    355, 355, 355, 401, 401, 0
};

// GLOBAL 0x453940
int g_cd_right[6] = {
    123, 225, 327, 123, 327, 0
};

// GLOBAL 0x453958
unsigned char g_cd_bottom[18] = {
    139, 1, 0, 0, 139, 1, 0, 0, 139, 1, 0, 0, 185, 1, 0, 0, 235, 1
};

/* ---- saori_face ---- */
// PIECE 0x453980

// GLOBAL 0x453980
int g_face_eyes[6] = {
    5, 7, 8, 7, 6, 5
};

// GLOBAL 0x453998
unsigned char g_face_mouth[167] = {
    9, 0, 0, 0, 9, 0, 0, 0, 10, 0, 0, 0, 11, 0, 0, 0, 12, 0, 0, 0,
    11, 0, 0, 0, 10, 0, 0, 0, 11, 0, 0, 0, 12, 0, 0, 0, 10, 0, 0, 0,
    9, 0, 0, 0, 11, 0, 0, 0, 12, 0, 0, 0, 11, 0, 0, 0, 10, 0, 0, 0,
    9, 0, 0, 0, 9, 0, 0, 0, 10, 0, 0, 0, 12, 0, 0, 0, 11, 0, 0, 0,
    10, 0, 0, 0, 12, 0, 0, 0, 10, 0, 0, 0, 9, 0, 0, 0, 9, 0, 0, 0,
    10, 0, 0, 0, 11, 0, 0, 0, 12, 0, 0, 0, 11, 0, 0, 0, 10, 0, 0, 0,
    11, 0, 0, 0, 12, 0, 0, 0, 10, 0, 0, 0, 11, 0, 0, 0, 12, 0, 0, 0,
    10, 0, 0, 0, 9, 0, 0, 0, 11, 0, 0, 0, 12, 0, 0, 0, 11, 0, 0, 0,
    10, 0, 0, 0, 0, 0, 0
};

/* ---- race_bet ---- */
// PIECE 0x453A68

// GLOBAL 0x453A68
int g_bet_left[12] = {
    251, 251, 251, 251, 251, 443, 443, 443, 443, 443, 30, 0
};

// GLOBAL 0x453A98
int g_bet_top[12] = {
    349, 373, 397, 421, 445, 349, 373, 397, 421, 445, 433, 0
};

// GLOBAL 0x453AC8
int g_bet_right[12] = {
    436, 436, 436, 436, 436, 628, 628, 628, 628, 628, 194, 0
};

// GLOBAL 0x453AF8
unsigned char g_bet_bottom[47] = {
    112, 1, 0, 0, 136, 1, 0, 0, 160, 1, 0, 0, 184, 1, 0, 0, 208, 1, 0, 0,
    112, 1, 0, 0, 136, 1, 0, 0, 160, 1, 0, 0, 184, 1, 0, 0, 208, 1, 0, 0,
    205, 1, 0, 0, 0, 0, 0
};

/* ---- card_face ---- */
// PIECE 0x453B50

// GLOBAL 0x453B50
int g_card_eyes[8] = {
    45, 47, 49, 48, 47, 46, 45, 0
};

// GLOBAL 0x453B70
int g_card_mouth[24] = {
    52, 54, 56, 55, 54, 53, 52, 53, 54, 53, 54, 55, 56, 54, 52, 53,
    54, 55, 54, 53, 55, 56, 54, 52
};

// GLOBAL 0x453BD0
short g_card_mouth_sad[45] = {
    57, 0, 58, 0, 59, 0, 60, 0, 59, 0, 58, 0, 59, 0, 60, 0,
    58, 0, 57, 0, 59, 0, 60, 0, 59, 0, 58, 0, 57, 0, 58, 0,
    60, 0, 59, 0, 60, 0, 59, 0, 58, 0, 57, 0, 0
};

/* ---- without a value, of one file each ---- */

/* ---- nothing uses it ---- */
// PIECE 0x454A70

// GLOBAL 0x454A70
int t_454A70[3];

/* ---- lzs ---- */
// PIECE 0x454A80

// GLOBAL 0x454A80
int g_lzs_ring[1025];

/* ---- sound ---- */
// PIECE 0x455DB8

// GLOBAL 0x455DB8
int g_wave_out;

// GLOBAL 0x455DBC
int g_cd_track;

// GLOBAL 0x455DC0
int g_cd_pos[2];

// GLOBAL 0x455DC8
int g_wave_mem;

// GLOBAL 0x455DCC
int g_wave_data;

// GLOBAL 0x455DD0
int g_wave_hdr_data;

// GLOBAL 0x455DD4
int g_wave_hdr_size;

// GLOBAL 0x455DD8
int g_wave_hdr_recorded;

// GLOBAL 0x455DDC
int g_wave_hdr_user;

// GLOBAL 0x455DE0
int g_wave_hdr_flags;

// GLOBAL 0x455DE4
int g_wave_hdr_loops;

// GLOBAL 0x455DE8
int g_wave_hdr_next;

// GLOBAL 0x455DEC
int g_wave_hdr_reserved[291];

// GLOBAL 0x456278
int g_cd_on;

// GLOBAL 0x45627C
int g_cd_dev;

// GLOBAL 0x456280
int g_wave_on[2];

// GLOBAL 0x456288
int g_wave_now;

// GLOBAL 0x45628C
char g_wave_now_data[38];

/* ---- font ---- */
// PIECE 0x4563B0

// GLOBAL 0x4563B0
int g_font_list;

// GLOBAL 0x4563B4
char g_font_count[6];

/* ---- card_main ---- */
// PIECE 0x4563BC

// GLOBAL 0x4563BC
int g_card_first;

/* ---- title_logo ---- */
// PIECE 0x4563C0

// GLOBAL 0x4563C0
int g_walk_cel[3];

// GLOBAL 0x4563CC
int g_walk3_cel;

// GLOBAL 0x4563D0
int g_walk_wait[3];

// GLOBAL 0x4563DC
int g_walk3_wait;

// GLOBAL 0x4563E0
int g_title_menu_on[2];

// GLOBAL 0x4563E8
int g_walk_step[3];

// GLOBAL 0x4563F4
int g_walk3_step;

// GLOBAL 0x4563F8
int g_walk_x[3];

// GLOBAL 0x456404
int g_walk3_x;

// GLOBAL 0x456408
int g_walk_y[3];

// GLOBAL 0x456414
int g_walk3_y;

// GLOBAL 0x456418
int g_title_mesh;

// GLOBAL 0x45641C
int g_title_start_on[2];

/* ---- menu_main ---- */
// PIECE 0x456438

// GLOBAL 0x456438
int g_visited_news;

// GLOBAL 0x45643C
int g_visited_scenario;

// GLOBAL 0x456440
int g_visited_game;

// GLOBAL 0x456444
int g_visited_corner;

// GLOBAL 0x456448
int g_visited_illust;

// GLOBAL 0x45644C
int g_visited_song;

// GLOBAL 0x456450
int g_visited_doujin;

// GLOBAL 0x456454
int g_visited_works;

// GLOBAL 0x456458
int g_visited_janki;

// GLOBAL 0x45645C
int g_visited_filsnown;

// GLOBAL 0x456460
int g_visited_shizuku;

// GLOBAL 0x456464
int g_visited_kizuato;

// GLOBAL 0x456468
int g_visited_unmade;

// GLOBAL 0x45646C
int g_visited_vote[7];

// GLOBAL 0x456488
int g_cursor;

// GLOBAL 0x45648C
int g_cursor_talk;

// GLOBAL 0x456490
int g_cursor_news;

// GLOBAL 0x456494
int g_cursor_scenario;

// GLOBAL 0x456498
int g_cursor_game;

// GLOBAL 0x45649C
int g_cursor_corner;

// GLOBAL 0x4564A0
int g_cursor_works;

// GLOBAL 0x4564A4
int g_cursor_vote;

// GLOBAL 0x4564A8
int g_cursor_sub;

// GLOBAL 0x4564AC
int g_cursor_song[11];

/* ---- misc ---- */
// PIECE 0x4564F8

// GLOBAL 0x4564F8
int g_rnd_min;

// GLOBAL 0x4564FC
int g_rnd;

// GLOBAL 0x456500
int g_rnd_msec;

// GLOBAL 0x456504
int g_rnd_hour;

// GLOBAL 0x456508
int g_rnd_sec;

/* ---- gallery ---- */
// PIECE 0x456510

// GLOBAL 0x456510
int g_scroll_right;

// GLOBAL 0x456514
int g_scroll_top;

// GLOBAL 0x456518
int g_scroll_bottom;

// GLOBAL 0x45651C
int g_scroll_left[2];

/* ---- str ---- */
// PIECE 0x456528

// GLOBAL 0x456528
int g_printf_digit[3];

// GLOBAL 0x456534
int g_printf_args;

// GLOBAL 0x456538
int g_printf_out;

// GLOBAL 0x45653C
int g_printf_in;

/* ---- menu_text ---- */
// PIECE 0x456544

// GLOBAL 0x456544
int g_talk_pos;

// GLOBAL 0x456548
char g_talk_now[6];

/* ---- card_text ---- */
// PIECE 0x456550

// GLOBAL 0x456550
int g_card_talk_now;

// GLOBAL 0x456554
char g_card_talk_pos[10];

/* ---- input ---- */
// PIECE 0x456560

// GLOBAL 0x456560
char g_keys;

// GLOBAL 0x456561
char g_key_lbutton;

// GLOBAL 0x456562
char g_key_rbutton[6];

// GLOBAL 0x456568
char g_key_back[5];

// GLOBAL 0x45656D
char g_key_return[19];

// GLOBAL 0x456580
char g_key_space[5];

// GLOBAL 0x456585
char g_key_left;

// GLOBAL 0x456586
char g_key_up;

// GLOBAL 0x456587
char g_key_right;

// GLOBAL 0x456588
int g_key_down[12];

// GLOBAL 0x4565B8
short g_key_x;

// GLOBAL 0x4565BA
char g_key_z[8];

// GLOBAL 0x4565C2
short g_key_pad2;

// GLOBAL 0x4565C4
short g_key_pad4;

// GLOBAL 0x4565C6
short g_key_pad6;

// GLOBAL 0x4565C8
int g_key_pad8[39];

/* ---- text ---- */
// PIECE 0x456698

// GLOBAL 0x456698
int g_text_x;

// GLOBAL 0x45669C
int g_text_y;

// GLOBAL 0x4566A0
int g_glyph_bits[1250];

// GLOBAL 0x457A28
int g_glyph[1250];

// GLOBAL 0x458DB0
int g_glyph_w;

// GLOBAL 0x458DB4
int g_glyph_h[4];

// GLOBAL 0x458DC4
char g_text_left[6];

/* ---- saori_face ---- */
// PIECE 0x4595A0

// GLOBAL 0x4595A0
int g_face_time;

// GLOBAL 0x4595A4
int g_face_talking;

// GLOBAL 0x4595A8
int g_face_blinking;

// GLOBAL 0x4595AC
int g_face_mouth_step;

// GLOBAL 0x4595B0
int g_face_type;

// GLOBAL 0x4595B4
int g_face_eye_step;

/* ---- card_face ---- */
// PIECE 0x4595BC

// GLOBAL 0x4595BC
int g_card_face_time;

// GLOBAL 0x4595C0
int g_card_face_talking;

// GLOBAL 0x4595C4
int g_card_face_blinking;

// GLOBAL 0x4595C8
int g_card_mouth_step;

// GLOBAL 0x4595CC
int g_card_face_type;

// GLOBAL 0x4595D0
int g_card_eye_step;

/* ---- without a value, shared by all files; the sizes are only the distance to the next ---- */

// GLOBAL 0x4596F4
int g_dib[84];

// GLOBAL 0x459844
int g_dib_rgb[3];

// GLOBAL 0x459850
int g_dib_buf[140];

// GLOBAL 0x459A80
int g_dib_rgb_buf[266];

// GLOBAL 0x459EA8
int g_timer2[4];

// GLOBAL 0x459EB8
int g_timer1;

// GLOBAL 0x459EBC
int g_hwnd[210];

// GLOBAL 0x45A204
int g_cd_mode;

// GLOBAL 0x45A208
int g_clear_color;

// GLOBAL 0x45A20C
int g_frame_on;

// GLOBAL 0x45A210
int g_race_cip_mem;

// GLOBAL 0x45A214
int g_menu_back_mem;

// GLOBAL 0x45A218
int g_menu_back_map;

// GLOBAL 0x45A21C
int g_goal_count;

// GLOBAL 0x45A220
int g_menu_cursor;

// GLOBAL 0x45A224
int g_pal_sem[3];

// GLOBAL 0x45A230
int g_vote_now;

// GLOBAL 0x45A234
int g_vote_now_1;

// GLOBAL 0x45A238
int g_vote_now_2;

// GLOBAL 0x45A23C
int g_vote_now_3;

// GLOBAL 0x45A240
int g_race_cip;

// GLOBAL 0x45A244
int g_area_on[2];

// GLOBAL 0x45A24C
int g_menu_cip_mem;

// GLOBAL 0x45A250
int g_view_end;

// GLOBAL 0x45A254
int g_lup_y;

// GLOBAL 0x45A258
int g_lup_x;

// GLOBAL 0x45A25C
int g_card_cursor_type[2];

// GLOBAL 0x45A264
int g_menu_spr[13];

// GLOBAL 0x45A298
int g_ok_pressed;

// GLOBAL 0x45A29C
int g_card_review;

// GLOBAL 0x45A2A0
int g_scene_level;

// GLOBAL 0x45A2A4
int g_rdown_y;

// GLOBAL 0x45A2A8
int g_rdown_x;

// GLOBAL 0x45A2AC
int g_text_skip[2];

// GLOBAL 0x45A2B4
int g_card_pokes;

// GLOBAL 0x45A2B8
int g_money;

// GLOBAL 0x45A2BC
int g_key_sem;

// GLOBAL 0x45A2C0
int g_race_back_cip;

// GLOBAL 0x45A2C4
int g_card_cpu_knew[3];

// GLOBAL 0x45A2D0
char g_pal;

// GLOBAL 0x45A2D1
char g_pal_g;

// GLOBAL 0x45A2D2
char g_pal_b;

// GLOBAL 0x45A2D3
char g_pal_flags[977];

// GLOBAL 0x45A6A4
char g_pal_245;

// GLOBAL 0x45A6A5
char g_pal_245_g;

// GLOBAL 0x45A6A6
char g_pal_245_b[42];

// GLOBAL 0x45A6D0
int g_other_window[3];

// GLOBAL 0x45A6DC
int g_lbutton;

// GLOBAL 0x45A6E0
int g_race_spr;

// GLOBAL 0x45A6E4
int g_card_result_mesh;

// GLOBAL 0x45A6E8
int g_text_time;

// GLOBAL 0x45A6EC
int g_race_spr_mem;

// GLOBAL 0x45A6F0
int g_button_count[4];

// GLOBAL 0x45A700
int g_vote_done;

// GLOBAL 0x45A704
int g_vote_done_1;

// GLOBAL 0x45A708
int g_vote_done_2;

// GLOBAL 0x45A70C
int g_vote_done_3;

// GLOBAL 0x45A710
int g_text_dc;

// GLOBAL 0x45A714
int g_screen_mem;

// GLOBAL 0x45A718
int g_text_shadow;

// GLOBAL 0x45A71C
int g_bet_cursor;

// GLOBAL 0x45A720
int g_card_stage_mesh;

// GLOBAL 0x45A724
int g_vote_page;

// GLOBAL 0x45A728
int g_wave_busy[2];

// GLOBAL 0x45A730
int g_manual_cip[10];

// GLOBAL 0x45A758
int g_manual_back_map;

// GLOBAL 0x45A75C
int g_client_w;

// GLOBAL 0x45A760
int g_client_h;

// GLOBAL 0x45A764
int g_card_pick1;

// GLOBAL 0x45A768
int g_card_pick2;

// GLOBAL 0x45A76C
int g_redraw;

// GLOBAL 0x45A770
int g_card_spr;

// GLOBAL 0x45A774
int g_card_point_rule[3];

// GLOBAL 0x45A780
int g_msg[64];

// GLOBAL 0x45A880
int g_card_stage[2];

// GLOBAL 0x45A888
int g_card_result;

// GLOBAL 0x45A88C
int g_mouse_y;

// GLOBAL 0x45A890
int g_mouse_x;

// GLOBAL 0x45A894
int g_frame_h;

// GLOBAL 0x45A898
int g_frame_w;

// GLOBAL 0x45A89C
int g_thread;

// GLOBAL 0x45A8A0
int g_card_no;

// GLOBAL 0x45A8A4
int g_card_open;

// GLOBAL 0x45A8A8
int g_card_taken;

// GLOBAL 0x45A8AC
int g_card_known;

// GLOBAL 0x45A8B0
int g_card_memory[116];

// GLOBAL 0x45AA80
int g_menubar_h;

// GLOBAL 0x45AA84
int g_screen[2];

// GLOBAL 0x45AA8C
int g_card_cip_mem;

// GLOBAL 0x45AA90
int g_card_cip[4];

// GLOBAL 0x45AAA0
int g_race_se_move;

// GLOBAL 0x45AAA4
int g_race_se_coin;

// GLOBAL 0x45AAA8
int g_race_se_start;

// GLOBAL 0x45AAAC
int g_race_se_count;

// GLOBAL 0x45AAB0
int g_race_se_go[6];

// GLOBAL 0x45AAC8
int g_card_stage_on;

// GLOBAL 0x45AACC
int g_menu_spr_mem;

// GLOBAL 0x45AAD0
int g_race_back_cip_mem;

// GLOBAL 0x45AAD4
int g_ldown_y;

// GLOBAL 0x45AAD8
int g_instance;

// GLOBAL 0x45AADC
int g_ldown_x;

// GLOBAL 0x45AAE0
int g_goal_order;

// GLOBAL 0x45AAE4
int g_goal_second[4];

// GLOBAL 0x45AAF4
int g_menu_cip;

// GLOBAL 0x45AAF8
int g_race_review;

// GLOBAL 0x45AAFC
int g_card_back_cip;

// GLOBAL 0x45AB00
int g_vote_rank;

// GLOBAL 0x45AB04
int g_vote_rank_1;

// GLOBAL 0x45AB08
int g_vote_rank_2;

// GLOBAL 0x45AB0C
int g_vote_rank_3;

// GLOBAL 0x45AB10
int g_ex;

// GLOBAL 0x45AB14
int g_ex_spr;

// GLOBAL 0x45AB18
int g_ex_cip_mem;

// GLOBAL 0x45AB1C
int g_ex_cip[17];

// GLOBAL 0x45AB60
int g_find_proc;

// GLOBAL 0x45AB64
int g_unused_45ab64;

// GLOBAL 0x45AB68
int g_card_cursor_on;

// GLOBAL 0x45AB6C
int g_text_nowait;

// GLOBAL 0x45AB70
int g_manual_cip_mem;

// GLOBAL 0x45AB74
int g_state;

// GLOBAL 0x45AB78
int g_scene_dark;

// GLOBAL 0x45AB7C
int g_rbutton;

// GLOBAL 0x45AB80
int g_other_found[2];

// GLOBAL 0x45AB88
int g_card_combo;

// GLOBAL 0x45AB8C
int g_card_combo_cpu;

// GLOBAL 0x45AB90
int g_card_back_mem;

// GLOBAL 0x45AB94
int g_cancel_pressed;

// GLOBAL 0x45AB98
int g_menu_color;

// GLOBAL 0x45AB9C
int g_card_wins;

// GLOBAL 0x45ABA0
int g_screen_copy;

// GLOBAL 0x45ABA4
int g_font_size;

// GLOBAL 0x45ABA8
int g_screen_w;

// GLOBAL 0x45ABAC
int g_card_back_cip_mem;

// GLOBAL 0x45ABB0
int g_text_color;

// GLOBAL 0x45ABB4
int g_text_key_wait;

// GLOBAL 0x45ABB8
int g_window_on;

// GLOBAL 0x45ABBC
int g_menu_buttons_on;

// GLOBAL 0x45ABC0
int g_view_buttons_on;

// GLOBAL 0x45ABC4
int g_screen_h;

// GLOBAL 0x45ABC8
int g_bet_cursor_on[2];

// GLOBAL 0x45ABD0
int g_area_up_left;

// GLOBAL 0x45ABD4
int g_area_up_top;

// GLOBAL 0x45ABD8
int g_area_up_right;

// GLOBAL 0x45ABDC
int g_area_up_bottom;

// GLOBAL 0x45ABE0
int g_area_down_left;

// GLOBAL 0x45ABE4
int g_area_down_top;

// GLOBAL 0x45ABE8
int g_area_down_right;

// GLOBAL 0x45ABEC
int g_area_down_bottom;

// GLOBAL 0x45ABF0
int g_area_left_left;

// GLOBAL 0x45ABF4
int g_area_left_top;

// GLOBAL 0x45ABF8
int g_area_left_right;

// GLOBAL 0x45ABFC
int g_area_left_bottom;

// GLOBAL 0x45AC00
int g_area_right_left;

// GLOBAL 0x45AC04
int g_area_right_top;

// GLOBAL 0x45AC08
int g_area_right_right;

// GLOBAL 0x45AC0C
int g_area_right_bottom;

// GLOBAL 0x45AC10
int g_area_upleft_left;

// GLOBAL 0x45AC14
int g_area_upleft_top;

// GLOBAL 0x45AC18
int g_area_upleft_right;

// GLOBAL 0x45AC1C
int g_area_upleft_bottom;

// GLOBAL 0x45AC20
int g_area_upright_left;

// GLOBAL 0x45AC24
int g_area_upright_top;

// GLOBAL 0x45AC28
int g_area_upright_right;

// GLOBAL 0x45AC2C
int g_area_upright_bottom;

// GLOBAL 0x45AC30
int g_area_downleft_left;

// GLOBAL 0x45AC34
int g_area_downleft_top;

// GLOBAL 0x45AC38
int g_area_downleft_right;

// GLOBAL 0x45AC3C
int g_area_downleft_bottom;

// GLOBAL 0x45AC40
int g_area_downright_left;

// GLOBAL 0x45AC44
int g_area_downright_top;

// GLOBAL 0x45AC48
int g_area_downright_right;

// GLOBAL 0x45AC4C
int g_area_downright_bottom;

// GLOBAL 0x45AC50
int g_menu_se_move;

// GLOBAL 0x45AC54
int g_menu_se_ok;

// GLOBAL 0x45AC58
int g_menu_se_cancel[8];

// GLOBAL 0x45AC78
int g_race_back_mem;

// GLOBAL 0x45AC7C
int g_wave_sem;

// GLOBAL 0x45AC80
int g_window_big;

// GLOBAL 0x45AC84
int g_screen_lit;

// GLOBAL 0x45AC88
int g_caption_h;

// GLOBAL 0x45AC8C
int g_rup_y;

// GLOBAL 0x45AC90
int g_no_flip;

// GLOBAL 0x45AC94
int g_rup_x;

// GLOBAL 0x45AC98
int g_card_spr_mem;

// GLOBAL 0x45AC9C
int g_race_back_map;

// GLOBAL 0x45ACA0
int g_screen_copy_mem;

// GLOBAL 0x45ACA4
int g_card_cursor;

// GLOBAL 0x45ACA8
int g_card_back_map;

// GLOBAL 0x45ACAC
int g_race_result_on;

// GLOBAL 0x45ACB0
int g_runner[5];

// GLOBAL 0x45ACC4
int g_runner_state[7];

// GLOBAL 0x45ACE0
int g_runner0_power[14];

// GLOBAL 0x45AD18
int g_runner1_power[14];

// GLOBAL 0x45AD50
int g_runner2_power[14];

// GLOBAL 0x45AD88
int g_runner3_power[14];

// GLOBAL 0x45ADC0
int g_runner4_power[2];

// GLOBAL 0x45ADC8
int g_card_points;

// GLOBAL 0x45ADCC
int g_card_points_cpu;

// GLOBAL 0x45ADD0
int g_text_delay[4];

// GLOBAL 0x45ADE0
int g_card_se_move;

// GLOBAL 0x45ADE4
int g_card_se_pick;

// GLOBAL 0x45ADE8
int g_card_se_open;

// GLOBAL 0x45ADEC
int g_card_se_hit[7];

// GLOBAL 0x45AE08
int g_desktop_h[2];

// GLOBAL 0x45AE10
int g_odds;

// GLOBAL 0x45AE14
int g_bets[9];

// GLOBAL 0x45AE38
int g_odds_5;

// GLOBAL 0x45AE3C
int g_bets_5[9];

// GLOBAL 0x45AE60
int g_desktop_w[4];

// GLOBAL 0x45AE70
char g_pal_org;

// GLOBAL 0x45AE71
char g_pal_org_g;

// GLOBAL 0x45AE72
char g_pal_org_b;

// GLOBAL 0x45AE73
char g_pal_org_flags[977];

// GLOBAL 0x45B244
char g_pal_org_245;

// GLOBAL 0x45B245
char g_pal_org_245_g;

// GLOBAL 0x45B246
char g_pal_org_245_b[42];

// GLOBAL 0x45B270
int g_manual_back_mem;

// GLOBAL 0x45B274
int g_top_page;

// GLOBAL 0x45B278
int g_card_pairs;

// GLOBAL 0x45B27C
int g_card_pairs_cpu;

// GLOBAL 0x45B280
int g_menu_back_cip_mem;

// GLOBAL 0x45B284
int g_fading;

// GLOBAL 0x45B288
int g_menu_back_cip;

// GLOBAL 0x45B28C
int g_card_cpu_first;

// GLOBAL 0x45B290
int g_view_cursor;

// GLOBAL 0x45B294
int g_text_end[3];

// GLOBAL 0x45B2A0
int g_chip_mask[376];

// GLOBAL 0x45B880
int g_chip[64];

// GLOBAL 0x45B980
int g_chip_tmp[256];

// GLOBAL 0x45BD80
int g_sys_color_no[148];

// GLOBAL 0x45BFD0
char g_pal_fade;

// GLOBAL 0x45BFD1
char g_pal_fade_g;

// GLOBAL 0x45BFD2
char g_pal_fade_b;

// GLOBAL 0x45BFD3
char g_pal_fade_flags[1021];

// GLOBAL 0x45C3D0
char g_sys_color[79];

// GLOBAL 0x45C41F
char g_pal_mask_1;

// GLOBAL 0x45C420
int g_pal_mask[64];

// GLOBAL 0x45C520
int g_pal_saved[256];

// GLOBAL 0x45C920
int g_hpal[4];

// GLOBAL 0x45C930
int g_pic_opaque;

// GLOBAL 0x45C934
int g_pic_show;

// GLOBAL 0x45C938
int g_pic_x;

// GLOBAL 0x45C93C
int g_pic_y;

// GLOBAL 0x45C940
int g_pic_mem;

// GLOBAL 0x45C944
int g_pic_data;

// GLOBAL 0x45C948
int g_pic_color;

// GLOBAL 0x45C94C
int g_pic_mesh;

// GLOBAL 0x45C950
int g_pic_mesh_color[360];

// GLOBAL 0x45CEF0
int g_layer_show;

// GLOBAL 0x45CEF4
int g_layer_x;

// GLOBAL 0x45CEF8
int g_layer_y;

// GLOBAL 0x45CEFC
int g_layer_w;

// GLOBAL 0x45CF00
int g_layer_h;

// GLOBAL 0x45CF04
int g_layer_mem;

// GLOBAL 0x45CF08
int g_layer_data;

// GLOBAL 0x45CF0C
int g_layer1_show[112];

// GLOBAL 0x45D0CC
int g_layer17_show[7];

// GLOBAL 0x45D0E8
int g_layer18_show[21];

// GLOBAL 0x45D13C
int g_layer21_show[7];

// GLOBAL 0x45D158
int g_layer22_show[28];

// GLOBAL 0x45D1C8
int g_layer26_show;

// GLOBAL 0x45D1CC
int g_layer26_x;

// GLOBAL 0x45D1D0
int g_layer26_y[4];

// GLOBAL 0x45D1E0
int g_layer26_data[8];
