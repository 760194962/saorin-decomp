/* The settings, the buttons and the saved games of LVNSX.EXE's port, drawn over the darkened picture with the
 * program's own font (KNJ_ALL.KNJ) in the colours of its menus: white for the chosen entry, grey for the rest.
 * Order and wording are those of the ports of WHITE ALBUM and To Heart; 見た文章は速く is what Kizuato's dialog says.
 * The font has no per cent sign and no slash (k_own has them) and no small letters: the English
 * is in capitals.  The questions are worded and laid out as the program asks its own (ask_yesno, 0x40ed90), and the
 * lists of saved games as Kizuato, whose program this is, lays out its own (slot_menu 0x40b0a0, slot_draw, in lvns2-decomp):
 * this program has no such screen, but its font holds every character of it.
 * What the player chose is in <save>/lvnsx.cfg. */
#ifdef LVNSX
#include "recomp_rt.h"
#include "audio.h"
#include "lvnsx_port.h"
#include "overlay.h"
#include <stdlib.h>
#include <string.h>

LvConfig cfg;
enum { VK_OK = 0x0d, VK_ESC = 0x1b, VK_HIDE = 0x20, VK_LEFT_ = 0x25, VK_UP_ = 0x26, VK_RIGHT_ = 0x27, VK_DOWN_ = 0x28 };
/* Buttons: SDL's numbers, with A and B, X and Y as the Switch prints them (SDL goes by the place); ZL and ZR are axes. */
enum { PAD_ZL = 100, PAD_ZR = 101 };

/* ---- the settings ---- */
static char s_cfg[1100];
static void defaults_values(void) {    /* the first part of the settings, but not the language */
    cfg.bgm = cfg.se = 100;
    cfg.auto_ms = 2000;
    cfg.skip_all = cfg.seen_fast = cfg.scale = 0;
}
static void defaults_buttons(void) {
    static const int pad[ACT_COUNT] = { SDL_CONTROLLER_BUTTON_A, SDL_CONTROLLER_BUTTON_B, SDL_CONTROLLER_BUTTON_Y, SDL_CONTROLLER_BUTTON_X,
        SDL_CONTROLLER_BUTTON_LEFTSHOULDER, PAD_ZR, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER };
    memcpy(cfg.pad, pad, sizeof pad);
    cfg.stick = 0;
    cfg.touch = 1;
}
static const char *const k_act_key[ACT_COUNT] = { "pad_ok", "pad_cancel", "pad_menu", "pad_log", "pad_auto", "pad_hold", "pad_skip" };
static void apply(void) { audio_port_volume(cfg.bgm, cfg.se); }
static void save(void) {
    FILE *f = rc_save_open(s_cfg, "w");
    if (!f) return;
    fprintf(f, "bgm=%d\nse=%d\nauto_ms=%d\nskip_all=%d\nseen_fast=%d\nscale=%d\nlang=%d\nstick_pointer=%d\ntouch=%d\n",
            cfg.bgm, cfg.se, cfg.auto_ms, cfg.skip_all, cfg.seen_fast, cfg.scale, cfg.lang, cfg.stick, cfg.touch);
    for (int i = 0; i < ACT_COUNT; i++) fprintf(f, "%s=%d\n", k_act_key[i], cfg.pad[i]);
    rc_save_close(f, s_cfg);
}
static int bindable(int b) {
    return b == PAD_ZL || b == PAD_ZR || (b >= SDL_CONTROLLER_BUTTON_A && b <= SDL_CONTROLLER_BUTTON_BACK) ||
           (b >= SDL_CONTROLLER_BUTTON_LEFTSTICK && b <= SDL_CONTROLLER_BUTTON_RIGHTSHOULDER);
}
static int within(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
void mn_init(const char *save_dir) {
    char l[300], key[40], old[1100]; int v, pad[ACT_COUNT];
    defaults_values(); defaults_buttons();
    cfg.lang = 0;
    snprintf(s_cfg, sizeof s_cfg, "%s/lvnsx.cfg", save_dir);
    FILE *f = fopen(s_cfg, "r");
    if (f) {
        memcpy(pad, cfg.pad, sizeof pad);
        while (fgets(l, sizeof l, f)) {
            if (sscanf(l, "%39[^=]=%d", key, &v) != 2) continue;
            if (!strcmp(key, "bgm")) cfg.bgm = within(v, 0, 100) / 5 * 5;
            else if (!strcmp(key, "se")) cfg.se = within(v, 0, 100) / 5 * 5;
            else if (!strcmp(key, "auto_ms")) cfg.auto_ms = within(v, 500, 5000) / 500 * 500;
            else if (!strcmp(key, "skip_all")) cfg.skip_all = v != 0;
            else if (!strcmp(key, "seen_fast")) cfg.seen_fast = v != 0;
            else if (!strcmp(key, "scale")) cfg.scale = within(v, 0, 2);
            else if (!strcmp(key, "lang")) cfg.lang = v != 0;
            else if (!strcmp(key, "stick_pointer")) cfg.stick = v != 0;
            else if (!strcmp(key, "touch")) cfg.touch = v != 0;
            for (int i = 0; i < ACT_COUNT; i++) if (!strcmp(key, k_act_key[i])) pad[i] = v;
        }
        fclose(f);
        int good = 1;      /* every action has a button, and each its own */
        for (int i = 0; i < ACT_COUNT; i++) {
            if (!bindable(pad[i])) good = 0;
            for (int j = 0; j < i; j++) if (pad[i] == pad[j]) good = 0;
        }
        if (good) memcpy(cfg.pad, pad, sizeof pad);
    } else {    /* the first time: what it had in the file the two programs shared */
        snprintf(old, sizeof old, "%s/port.cfg", save_dir);
        if ((f = fopen(old, "r")) != NULL) {
            while (fgets(l, sizeof l, f)) {
                if (sscanf(l, "scale %d", &v) == 1) cfg.scale = within(v, 0, 2);
                else if (sscanf(l, "bgm %d", &v) == 1) cfg.bgm = within(v, 0, 10) * 10;
                else if (sscanf(l, "se %d", &v) == 1) cfg.se = within(v, 0, 10) * 10;
            }
            fclose(f);
        }
        save();
    }
    apply();
}

/* ---- the program's font ---- */
enum { KNJ = 0x41c764, G_ARROW = 222, G_BACK = -2, G_PERCENT = -3, G_SLASH = -4, G_NONE = -1 };
static const uint8_t k_own[2][72] = {
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 0x00, 0x20, 0x19, 0x80, 0x40, 0x30, 0xc0, 0x40, 0x30, 0xc0, 0x80, 0x70, 0xe1, 0x00, 0x70, 0xe2, 0x00,
      0x70, 0xe2, 0x00, 0x30, 0xc4, 0x00, 0x30, 0xc8, 0x00, 0x19, 0x90, 0x00, 0x0f, 0x11, 0xf8, 0x00, 0x23, 0x9c, 0x00, 0x43, 0x0c, 0x00, 0x83, 0x0c,
      0x00, 0x87, 0x0e, 0x01, 0x07, 0x0e, 0x02, 0x03, 0x0c, 0x04, 0x03, 0x0c, 0x04, 0x03, 0x9c, 0x08, 0x01, 0xf8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x30, 0x00, 0x00, 0x60, 0x00, 0x00, 0xc0, 0x00, 0x01, 0x80, 0x00, 0x01, 0x80,
      0x00, 0x03, 0x00, 0x00, 0x06, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x18, 0x00, 0x00, 0x30, 0x00, 0x00, 0x60, 0x00, 0x00, 0xc0, 0x00, 0x01, 0x80, 0x00,
      0x03, 0x00, 0x00, 0x03, 0x00, 0x00, 0x06, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x18, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
};
static const struct { const char *chars; int first; } k_runs[] = {      /* characters that follow each other in the font */
    { "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789", 1 },
    { "あいうえおかきくけこさしすせそたちつてとなにぬねのはひふへほまみむめもやゆよらりるれろわをん", 37 },
    { "がぎぐげござじずぜぞだぢづでどばびぶべぼぱぴぷぺぽぁぃぅぇぉゃゅょっ", 83 },
    { "アイウエオカキクケコサシスセソタチツテトナニヌネノハヒフヘホマミムメモヤユヨラリルレロワヲン", 118 },
    { "ガギグゲゴザジズゼゾダヂヅデドバビブベボパピプペポァィゥェォャュョッ", 164 },
    { "()？！", 204 }, { "?", 206 }, { "-", 209 }, { "ー", 210 }, { "。、", 212 }, { ".,", 214 }, { "・", 216 },
};
static const char k_kanji[] =
    "設定音量効果自動送待時間秒見文章速画面拡大整数倍言語日本保存読込初期戻決消履歴押早切替左十字操作変更今場失上書年月分管削除先終理了選択下";     /* 了 stands after the kana in the font, not among the kanji */
static const short k_kanji_no[] = {
    1319, 1581, 354, 2164, 788, 369, 1002, 1669, 1400, 1445, 995, 491, 1846, 734, 1901, 1166, 1418, 387, 2038, 424, 1458, 1280, 1261, 1753,
    750, 779, 1709, 1992, 1926, 1428, 1686, 857, 1116, 520, 2050, 705, 1156, 2133, 2190, 336, 1386, 1314, 1449, 873, 1085, 991, 1385, 913,
    1917, 810, 860, 1185, 1012, 1179, 1122, 1722, 710, 1894, 483, 914, 1129, 1326, 1072, 2134, 221, 1350, 1464, 355 };
static int next_char(const char **s) {
    const unsigned char *p = (const unsigned char *)*s;
    int c = *p++, more = c >= 0xf0 ? 3 : c >= 0xe0 ? 2 : c >= 0xc0 ? 1 : 0;
    if (more) c &= 0x3f >> more;
    while (more-- > 0 && (*p & 0xc0) == 0x80) c = c << 6 | (*p++ & 0x3f);
    *s = (const char *)p;
    return c;
}
static int glyph(int ch) {
    const char *p; int n;
    if (ch == '%') return G_PERCENT;
    if (ch == '/' || ch == 0xff0f) return G_SLASH;
    if (ch >= 0xff10 && ch <= 0xff19) return 27 + ch - 0xff10;     /* a digit in a whole cell, as the program writes numbers */
    if (ch == 0x3000) return G_NONE;
    if (ch == '>') return G_ARROW;
    if (ch == '<') return G_BACK;
    for (size_t i = 0; i < sizeof k_runs / sizeof *k_runs; i++)
        for (p = k_runs[i].chars, n = 0; *p; n++) if (next_char(&p) == ch) return k_runs[i].first + n;
    for (p = k_kanji, n = 0; *p; n++) if (next_char(&p) == ch) return k_kanji_no[n];
    if (ch != ' ') fprintf(stderr, "[menu] no character %x\n", (unsigned)ch);
    return G_NONE;
}
static int dots(int g, uint32_t row[24]) {
    uint32_t h = RD(KNJ, 4);
    if (g >= 0 && !h) return 0;
    for (int y = 0; y < 24; y++) {
        uint32_t r = 0;
        for (int b = 0; b < 3; b++)
            r = r << 8 | (g == G_PERCENT || g == G_SLASH ? k_own[g == G_SLASH][y * 3 + b] : RD(h + (uint32_t)(g == G_BACK ? G_ARROW : g) * 72 + (uint32_t)(y * 3 + b), 1));
        if (g == G_BACK) { uint32_t m = 0; for (int i = 0; i < 24; i++) m |= (r >> i & 1) << (23 - i); r = m; }     /* the arrow the other way */
        row[y] = r;
    }
    return 1;
}
/* Kana and kanji keep the font's cell of 24 dots, letters and digits take their own width.  p NULL: only measures.
 * The shadow lies two dots down and to the right, as in the program (0x4025a0). */
static int text(uint32_t *p, int x, int y, uint32_t colour, const char *s) {
    uint32_t row[24];
    while (*s) {
        int ch = next_char(&s), g = glyph(ch), first = 0, last = 23;
        if (g == G_NONE || !dots(g, row)) { x += ch < 0x80 ? 10 : 24; continue; }
        if (ch < 0x80) {
            uint32_t any = 0;
            for (int j = 0; j < 24; j++) any |= row[j];
            while (first < 23 && !(any >> (23 - first) & 1)) first++;
            while (last > first && !(any >> (23 - last) & 1)) last--;
        }
        for (int pass = 0; p && pass < 2; pass++)
            for (int j = 0; j < 24; j++)
                for (int i = first; i <= last; i++) {
                    int px = x + i - first + (pass ? 0 : 2), py = y + j + (pass ? 0 : 2);
                    if ((row[j] >> (23 - i) & 1) && px >= 0 && px < 640 && py >= 0 && py < SCR_H) p[py * 640 + px] = pass ? colour : 0xff000000u;
                }
        x += ch < 0x80 ? last - first + 4 : 24;
    }
    return x;
}

/* ---- the pages ---- */
enum { PAGE_NONE, PAGE_SET, PAGE_PAD, PAGE_SAVE, PAGE_LOAD, PAGE_ASK, PAGE_MANAGE, PAGE_COPY };
enum { ASK_SAVE, ASK_LOAD, ASK_COPY, ASK_DELETE };
enum { VK_MANAGE = 0x100 };
enum { SLOT_X0 = 64, SLOT_X1 = 575, SLOT_Y = 40, SLOT_H = 120 };      /* Kizuato's three slots */
enum { ASK_X = 224, ASK_Y = 128 };  /* where the program puts its questions; the answers are two letters further in */         /* the button of the message log, in a list of saved games */
enum { I_BGM, I_SE, I_AUTO, I_AUTO_MS, I_SKIP, I_SEEN, I_SCALE, I_LANG, I_SAVE, I_LOAD, I_PAD, I_RESET, I_BACK, I_COUNT };
enum { P_STICK = ACT_COUNT, P_TOUCH, P_RESET, P_BACK, P_COUNT };
static int s_page, s_sel, s_capture, s_slot;
static int s_list;                  /* the list the question or the copying began in: PAGE_SAVE or PAGE_LOAD */
static int s_ask, s_to;             /* what the question is about; the slot a copy goes to */
static char s_status[96];
static const char *tr(const char *ja, const char *en) { return cfg.lang ? en : ja; }
static void status(const char *ja, const char *en) { snprintf(s_status, sizeof s_status, "%s", tr(ja, en)); }

static const char *const k_set[2][I_COUNT] = {
    { "BGMの音量", "効果音の音量", "自動送り", "自動送りの待ち時間", "スキップする文章", "見た文章は速く", "画面の拡大", "言語",
      "セーブ", "ロード", "ボタンの設定", "初期設定に戻す", "戻る" },
    { "BGM VOLUME", "SE VOLUME", "AUTO READ", "AUTO SPEED", "SKIP", "SEEN TEXT", "SCREEN", "LANGUAGE",
      "SAVE", "LOAD", "CONTROLS", "RESET TO DEFAULTS", "BACK" }
};
static const char *const k_pad[2][P_COUNT] = {
    { "決定", "キャンセル／文字を消す", "ゲームメニュー", "履歴／しおり管理", "自動送り", "押している間早送り", "スキップ切り替え",
      "左スティック", "タッチ操作", "初期設定に戻す", "戻る" },
    { "OK", "CANCEL / HIDE TEXT", "GAME MENU", "LOG / SAVE MANAGEMENT", "AUTO READ", "HOLD TO SKIP", "SKIP ON / OFF",
      "LEFT STICK", "TOUCH SCREEN", "RESET TO DEFAULTS", "BACK" }
};
static const char *pad_name(int b) {
    switch (b) {
    case PAD_ZL: return "ZL"; case PAD_ZR: return "ZR";
    case SDL_CONTROLLER_BUTTON_A: return "A"; case SDL_CONTROLLER_BUTTON_B: return "B";
    case SDL_CONTROLLER_BUTTON_X: return "X"; case SDL_CONTROLLER_BUTTON_Y: return "Y";
    case SDL_CONTROLLER_BUTTON_LEFTSHOULDER: return "L"; case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER: return "R";
    case SDL_CONTROLLER_BUTTON_LEFTSTICK: return "L3"; case SDL_CONTROLLER_BUTTON_RIGHTSTICK: return "R3";
    case SDL_CONTROLLER_BUTTON_BACK: return "-";
    }
    return "";
}
static int rows(void) { return s_page == PAGE_SET ? I_COUNT : s_page == PAGE_PAD ? P_COUNT : s_page == PAGE_ASK ? 2 : s_page == PAGE_MANAGE ? 3 : LV_SLOTS; }
static int row_y(int i) {
    switch (s_page) {
    case PAGE_SET: return 42 + i * 26 + (i >= I_SAVE) * 7 + (i >= I_RESET) * 7;
    case PAGE_PAD: return 44 + i * 29 + (i >= P_STICK) * 9 + (i >= P_RESET) * 9;
    case PAGE_ASK: return ASK_Y + 68 + i * 34;
    case PAGE_MANAGE: return 150 + i * 34;
    }
    return 46 + i * 31;
}
int  mn_is_open(void) { return s_page != PAGE_NONE; }
void mn_open(void) { s_page = PAGE_SET; s_sel = 0; s_capture = 0; s_status[0] = 0; play_flush(); }
void mn_close(void) { s_page = PAGE_NONE; s_capture = 0; }
static void go(int page, int sel) { s_page = page; s_sel = sel; s_capture = 0; s_status[0] = 0; }

static void change(int by, int round) {     /* the chosen value: left, right, or the button for OK, which goes round */
    s_status[0] = 0;
    int *v = NULL, lo = 0, hi = 1, step = 1;
    if (s_page == PAGE_SET)
        switch (s_sel) {
        case I_BGM: v = &cfg.bgm; hi = 100; step = 5; break;
        case I_SE: v = &cfg.se; hi = 100; step = 5; break;
        case I_AUTO: play_set_auto(!play_auto()); return;
        case I_AUTO_MS: v = &cfg.auto_ms; lo = 500; hi = 5000; step = 500; break;
        case I_SKIP: v = &cfg.skip_all; round = 1; break;
        case I_SEEN: v = &cfg.seen_fast; round = 1; break;
        case I_SCALE: v = &cfg.scale; hi = 2; round = 1; break;
        case I_LANG: v = &cfg.lang; round = 1; break;
        }
    else if (s_page == PAGE_PAD) v = s_sel == P_STICK ? &cfg.stick : s_sel == P_TOUCH ? &cfg.touch : NULL, round = 1;
    if (!v) return;
    *v += by * step;
    if (*v > hi) *v = round ? lo : hi;
    if (*v < lo) *v = round ? hi : lo;
    apply();
    if (v == &cfg.scale) rc_apply_video();
    save();
}
static void ask(int what) { s_ask = what; go(PAGE_ASK, 1); }    /* every question begins on no */
static void asked_back(void) {      /* no, or the button that takes back */
    if (s_ask == ASK_COPY) go(PAGE_COPY, s_to - 1);
    else if (s_ask == ASK_DELETE) go(PAGE_MANAGE, 1);
    else go(s_list, s_slot - 1);
}
static void do_slot(void) {
    int ok;
    switch (s_ask) {
    case ASK_SAVE:
        ok = lv_save(s_slot);
        go(PAGE_SAVE, s_slot - 1);
        if (ok) status("セーブ終了しました", "SAVED"); else status("セーブできません", "CANNOT SAVE");
        break;
    case ASK_LOAD: mn_close(); lv_load(s_slot); break;
    case ASK_COPY:
        ok = lv_copy(s_slot, s_to);
        go(s_list, s_to - 1);
        if (ok) status("コピーしました", "COPIED"); else status("コピーできません", "CANNOT COPY");
        break;
    case ASK_DELETE:
        ok = lv_delete(s_slot);
        go(s_list, s_slot - 1);
        if (ok) status("削除しました", "DELETED"); else status("削除できません", "CANNOT DELETE");
        break;
    }
}
static void manage(void) {          /* a slot that holds a game: copy it, remove it */
    if ((s_page != PAGE_SAVE && s_page != PAGE_LOAD) || s_sel >= LV_SLOTS || !lv_slot(s_sel + 1, NULL, 0)) return;
    s_list = s_page; s_slot = s_sel + 1;
    go(PAGE_MANAGE, 0);
}
static void choose(void) {
    char when[40];
    s_status[0] = 0;
    if (s_page == PAGE_SET)
        switch (s_sel) {
        case I_SAVE:
            if (lv_can_save()) go(PAGE_SAVE, 0); else status("今はセーブできません", "CANNOT SAVE NOW");
            break;
        case I_LOAD:
            if (lv_can_load()) go(PAGE_LOAD, 0); else status("今はロードできません", "CANNOT LOAD NOW");
            break;
        case I_PAD: go(PAGE_PAD, 0); break;
        case I_RESET: defaults_values(); apply(); rc_apply_video(); save(); status("初期設定に戻しました", "RESET"); break;
        case I_BACK: mn_close(); break;
        default: change(1, 1);
        }
    else if (s_page == PAGE_PAD) {
        if (s_sel < ACT_COUNT) s_capture = 1;
        else if (s_sel == P_RESET) { defaults_buttons(); save(); status("初期設定に戻しました", "RESET"); }
        else if (s_sel == P_BACK) go(PAGE_SET, I_PAD);
        else change(1, 1);
    } else if (s_page == PAGE_ASK) {
        if (s_sel == 0) do_slot(); else asked_back();
    } else if (s_page == PAGE_MANAGE) {
        if (s_sel == 0) go(PAGE_COPY, s_slot - 1);
        else if (s_sel == 1) ask(ASK_DELETE);
        else go(s_list, s_slot - 1);
    } else if (s_page == PAGE_COPY) {
        if (s_sel + 1 != s_slot) {
            s_to = s_sel + 1;
            if (lv_slot(s_to, when, sizeof when)) ask(ASK_COPY); else { s_ask = ASK_COPY; do_slot(); }
        }
    } else {
        int used = lv_slot(s_sel + 1, when, sizeof when);
        if (s_page == PAGE_LOAD && !used) return;
        s_slot = s_sel + 1; s_list = s_page; s_ask = s_page == PAGE_SAVE ? ASK_SAVE : ASK_LOAD;
        if (s_page == PAGE_SAVE ? used : lv_playing()) ask(s_ask); else do_slot();
    }
}
static void back(void) {
    if (s_page == PAGE_PAD) go(PAGE_SET, I_PAD);
    else if (s_page == PAGE_SAVE || s_page == PAGE_LOAD) go(PAGE_SET, s_page == PAGE_SAVE ? I_SAVE : I_LOAD);
    else if (s_page == PAGE_ASK) asked_back();
    else if (s_page == PAGE_MANAGE) go(s_list, s_slot - 1);
    else if (s_page == PAGE_COPY) go(PAGE_MANAGE, 0);
    else mn_close();
}
static void key(int vk) {
    int n = rows();
    if (s_capture) { if (vk == VK_ESC) { s_capture = 0; status("変更なし", "NOT CHANGED"); } return; }
    if (vk == VK_UP_) s_sel = (s_sel + n - 1) % n;
    else if (vk == VK_DOWN_) s_sel = (s_sel + 1) % n;
    else if (vk == VK_LEFT_) change(-1, 0);
    else if (vk == VK_RIGHT_) change(1, 0);
    else if (vk == VK_OK) choose();
    else if (vk == VK_ESC) back();
    else if (vk == VK_MANAGE) manage();
}
static int is_list(void) { return s_page == PAGE_SAVE || s_page == PAGE_LOAD || s_page == PAGE_COPY; }
static void click(int x, int y) {
    if (s_capture) return;
    if (is_list()) {        /* a slot, or beside them: back, which is the other button in Kizuato */
        int i = (y - SLOT_Y) / SLOT_H;
        if (x >= SLOT_X0 && x <= SLOT_X1 && y >= SLOT_Y && i < LV_SLOTS) { s_sel = i; choose(); }
        else back();
        return;
    }
    for (int i = 0; i < rows(); i++)
        if (y >= row_y(i) && y < row_y(i) + 26) {
            s_sel = i;
            if (s_page == PAGE_SET && (i == I_BGM || i == I_SE || i == I_AUTO_MS) && x >= 300) change(x < 370 ? -1 : 1, 0);
            else choose();
            return;
        }
}
static void bind(int b) {
    s_capture = 0;
    if (!bindable(b)) { status("変更なし", "NOT CHANGED"); return; }
    for (int i = 0; i < ACT_COUNT; i++) if (cfg.pad[i] == b) cfg.pad[i] = cfg.pad[s_sel];      /* the two change places */
    cfg.pad[s_sel] = b;
    save();
}

/* ---- drawing ---- */
#define WHITE 0xffffffffu
#define GREY  0xffaaaaaau
static void backdrop(uint32_t *p) {     /* darker, and blurred, or the story's text shows between the lines */
    static uint32_t t[640 * SCR_H];
    enum { R = 8, N = 2 * R + 1 };
    for (int pass = 0; pass < 2; pass++) {
        const uint32_t *src = pass ? t : p; uint32_t *dst = pass ? p : t;
        int len = pass ? SCR_H : 640, lines = pass ? 640 : SCR_H, step = pass ? 640 : 1, k = pass ? 90 : 256;
        for (int l = 0; l < lines; l++) {
            const uint32_t *in = src + (pass ? l : l * 640); uint32_t *out = dst + (pass ? l : l * 640);
            unsigned r = 0, g = 0, b = 0;
            for (int i = -R; i <= R; i++) { uint32_t c = in[(i < 0 ? 0 : i) * step]; r += c >> 16 & 255; g += c >> 8 & 255; b += c & 255; }
            for (int i = 0; i < len; i++) {
                uint32_t a = in[(i + R + 1 < len ? i + R + 1 : len - 1) * step], s = in[(i > R ? i - R : 0) * step];
                out[i * step] = 0xff000000u | (r / N * k >> 8) << 16 | (g / N * k >> 8) << 8 | (b / N * k >> 8);
                r += (a >> 16 & 255) - (s >> 16 & 255); g += (a >> 8 & 255) - (s >> 8 & 255); b += (a & 255) - (s & 255);
            }
        }
    }
}
static void rule(uint32_t *p, int y) {
    for (int j = 0; j < 2; j++) for (int x = 18; x < 626; x++) p[(y + j + 1) * 640 + x] = 0xff000000u;
    for (int x = 16; x < 624; x++) p[y * 640 + x] = GREY;
}
static void row(uint32_t *p, int i, const char *label, const char *value, int vx, int arrows) {
    int y = row_y(i), on = i == s_sel;
    uint32_t c = on ? WHITE : GREY;
    if (on) text(p, 26, y, c, ">");
    text(p, 52, y, c, label);
    if (!value) return;
    int end = text(p, vx, y, c, value);
    if (on && arrows) { text(p, vx - 22, y, c, "<"); text(p, end + 6, y, c, ">"); }
}
static const char *slot_date(int slot, char *v, size_t cap) {
    char when[40]; int y, m, d, h, n;
    if (!lv_slot(slot, when, sizeof when) || sscanf(when, "%d/%d/%d %d:%d", &y, &m, &d, &h, &n) != 5) snprintf(v, cap, "ーーーー");
    else if (cfg.lang) snprintf(v, cap, "%04d/%02d/%02d  %02d.%02d", y, m, d, h, n);
    else snprintf(v, cap, "%d年%d月%d日 %d時%02d分", y, m, d, h, n);
    return v;
}
static void bar(uint32_t *p, int x0, int y0, int x1, int y1, uint32_t c) {     /* with the shadow the program gives its letters */
    for (int pass = 0; pass < 2; pass++) for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) {
        int px = x + (pass ? 0 : 2), py = y + (pass ? 0 : 2);
        if (px < 640 && py < SCR_H) p[py * 640 + px] = pass ? c : 0xff000000u;
    }
}
static char *wide(char *out, int v, int w) {        /* %!2d: digits in whole cells, blanks in front */
    char b[12]; int n = snprintf(b, sizeof b, "%*d", w, v);
    for (int i = 0; i < n; i++) {
        int ch = b[i] == ' ' ? 0x3000 : 0xff10 + b[i] - '0';
        *out++ = (char)(0xe0 | ch >> 12); *out++ = (char)(0x80 | (ch >> 6 & 63)); *out++ = (char)(0x80 | (ch & 63));
    }
    *out = 0;
    return out;
}
/* The slots as Kizuato draws them.  Its first line also counts the times the game was begun, which this program does not keep. */
static void slots(uint32_t *p) {
    char v[120], when[40], *o; int d[6], e = cfg.lang;
    if (s_status[0]) text(p, SLOT_X0, 8, WHITE, s_status);
    else text(p, SLOT_X0, 8, WHITE, s_page == PAGE_SAVE ? tr("セーブするしおりを選択して下さい", "CHOOSE A SLOT TO SAVE TO") :
        s_page == PAGE_LOAD ? tr("ロードするしおりを選択して下さい", "CHOOSE A SAVE TO LOAD") : tr("コピー先のしおりを選択して下さい", "CHOOSE A SLOT TO COPY TO"));
    for (int i = 0; i < LV_SLOTS; i++) {
        uint32_t c = i == s_sel ? WHITE : GREY; int y = i * SLOT_H;
        bar(p, SLOT_X0, y + 40, SLOT_X1, y + 43, c); bar(p, SLOT_X0, y + 44, SLOT_X0 + 3, y + 155, c);
        bar(p, SLOT_X1 - 3, y + 44, SLOT_X1, y + 155, c); bar(p, SLOT_X0, y + 152, SLOT_X1, y + 155, c);
        if (e) snprintf(v, sizeof v, "SAVE %d", i + 1); else { o = v + snprintf(v, sizeof v, "しおり　"); wide(o, i + 1, 1); }
        text(p, 96, y + 56, c, v);
        if (!lv_slot(i + 1, when, sizeof when) || sscanf(when, "%d/%d/%d %d:%d:%d", &d[0], &d[1], &d[2], &d[3], &d[4], &d[5]) != 6) {
            text(p, 272, y + 86, c, tr("データがありません", "NO DATA"));
            continue;
        }
        if (e) {
            snprintf(v, sizeof v, "%04d/%02d/%02d", d[0], d[1], d[2]); text(p, 272, y + 86, c, v);
            snprintf(v, sizeof v, "%02d.%02d.%02d", d[3], d[4], d[5]); text(p, 272, y + 116, c, v);
            continue;
        }
        o = wide(v, d[0], 4); o += sprintf(o, "年"); o = wide(o, d[1], 2); o += sprintf(o, "月"); o = wide(o, d[2], 2); sprintf(o, "日");
        text(p, 272, y + 86, c, v);
        o = wide(v, d[3], 2); o += sprintf(o, "時"); o = wide(o, d[4], 2); o += sprintf(o, "分"); o = wide(o, d[5], 2); sprintf(o, "秒");
        text(p, 272, y + 116, c, v);
    }
}
void mn_draw(uint32_t *p) {
    static const char *const scale[2][3] = { { "なめらか", "くっきり", "整数倍" }, { "SMOOTH", "SHARP", "WHOLE PIXELS" } };
    const char *yes = tr("する", "ON"), *no = tr("しない", "OFF");
    char v[60];
    int e = cfg.lang;
    backdrop(p);
    if (is_list()) { slots(p); return; }
    const char *title = s_page == PAGE_SET ? tr("設定", "SETTINGS") : s_page == PAGE_PAD ? tr("ボタンの設定", "CONTROLS") :
        (s_page == PAGE_ASK || s_page == PAGE_MANAGE ? s_list : s_page) == PAGE_SAVE ? tr("セーブ", "SAVE") : tr("ロード", "LOAD");
    if (s_page != PAGE_ASK) { text(p, 26, 6, WHITE, title); rule(p, 35); }
    if (s_status[0]) text(p, 614 - text(NULL, 0, 0, 0, s_status), 6, WHITE, s_status);
    switch (s_page) {
    case PAGE_SET:
        for (int i = 0; i < I_COUNT; i++) {
            const char *s = NULL;
            switch (i) {
            case I_BGM: snprintf(v, sizeof v, "%d%%", cfg.bgm); s = v; break;
            case I_SE: snprintf(v, sizeof v, "%d%%", cfg.se); s = v; break;
            case I_AUTO: s = play_auto() ? yes : no; break;
            case I_AUTO_MS: snprintf(v, sizeof v, "%d.%d%s", cfg.auto_ms / 1000, cfg.auto_ms % 1000 / 100, tr("秒", " SEC")); s = v; break;
            case I_SKIP: s = cfg.skip_all ? tr("すべて", "ALL TEXT") : tr("見た文章だけ", "SEEN ONLY"); break;
            case I_SEEN: s = cfg.seen_fast ? tr("する", "FAST") : tr("しない", "NORMAL"); break;
            case I_SCALE: s = scale[e][cfg.scale]; break;
            case I_LANG: s = tr("日本語", "ENGLISH"); break;
            }
            row(p, i, k_set[e][i], s, 340, 1);
        }
        rule(p, row_y(I_SAVE) - 5); rule(p, row_y(I_RESET) - 5);
        break;
    case PAGE_PAD:
        for (int i = 0; i < P_COUNT; i++)
            row(p, i, k_pad[e][i], i < ACT_COUNT ? s_capture && i == s_sel ? tr("押してください", "PRESS KEY") : pad_name(cfg.pad[i]) :
                i == P_STICK ? cfg.stick ? tr("ポインター", "POINTER") : tr("十字キー", "D-PAD") : i == P_TOUCH ? cfg.touch ? yes : no : NULL, e ? 440 : 380, i >= ACT_COUNT);
        rule(p, row_y(P_STICK) - 6); rule(p, row_y(P_RESET) - 6);
        break;
    case PAGE_ASK:
        if (s_ask == ASK_SAVE) snprintf(v, sizeof v, "%s", tr("セーブします", "SAVE."));
        else if (s_ask == ASK_LOAD) snprintf(v, sizeof v, "%s", tr("ロードします", "LOAD."));
        else if (s_ask == ASK_COPY) snprintf(v, sizeof v, e ? "COPY OVER SAVE %d." : "しおり %d に上書きします", s_to);
        else snprintf(v, sizeof v, e ? "DELETE SAVE %d." : "しおり %d を削除します", s_slot);
        text(p, ASK_X, ASK_Y, WHITE, v);
        text(p, ASK_X, ASK_Y + 30, WHITE, tr("よろしいですか？", "ARE YOU SURE?"));
        for (int i = 0; i < 2; i++)     /* the program's menus have no mark: the chosen one is white */
            text(p, ASK_X + 48, row_y(i), i == s_sel ? WHITE : GREY, i ? tr("いいえ", "NO") : tr("はい", "YES"));
        break;
    case PAGE_MANAGE:
        snprintf(v, sizeof v, "%d", s_slot);
        text(p, 52, 84, WHITE, v);
        text(p, 110, 84, WHITE, slot_date(s_slot, v, sizeof v));
        row(p, 0, tr("コピー", "COPY"), NULL, 0, 0);
        row(p, 1, tr("削除", "DELETE"), NULL, 0, 0);
        row(p, 2, tr("戻る", "BACK"), NULL, 0, 0);
        break;
    }
}

/* ---- the controller, the keyboard (for testing on a PC), a finger ---- */
static uint8_t s_down[128];         /* 1 + the action a button that is held stands for, or 0x80 | the arrow */
static int s_cancel_vk;             /* what B was when it went down */
static float s_ax, s_ay;
static int s_dir[4];                /* left up right down: how many things hold it */
static int s_repeat; static uint32_t s_repeat_at;
static void action(int act, int down) {
    if (ov_asking() && down) {
        if (act == ACT_OK || act == ACT_CANCEL) ov_ask_key(act == ACT_OK ? VK_OK : VK_ESC);
        return;
    }
    if (mn_is_open()) {
        if (act == ACT_HOLD) play_hold_skip(0);
        if (!down) ov_hold(act == ACT_OK ? VK_OK : act == ACT_MENU ? VK_ESC : s_cancel_vk, 0);
        else if (act == ACT_OK) key(VK_OK);
        else if (act == ACT_CANCEL) key(VK_ESC);
        else if (act == ACT_LOG) key(VK_MANAGE);
        return;
    }
    if (down && act != ACT_HOLD && act != ACT_SKIP && play_stop_skip()) return;     /* while it skips any of them ends that */
    if (act == ACT_OK && down && play_in_log() && !ov_cursor_active()) return;   /* reading back: the arrows move; with the pointer out it is a click, as in the program */
    switch (act) {
    case ACT_OK: ov_hold(VK_OK, down); break;
    case ACT_CANCEL: if (down) s_cancel_vk = play_b_cancels() ? VK_ESC : VK_HIDE; ov_hold(s_cancel_vk, down); break;
    case ACT_MENU: ov_hold(VK_ESC, down); break;
    case ACT_LOG: if (down) play_log(); break;
    case ACT_AUTO: if (down) play_set_auto(!play_auto()); break;
    case ACT_HOLD: play_hold_skip(down); break;
    case ACT_SKIP: if (down) play_toggle_skip(); break;
    }
}
static void arrow(int vk, int down) {
    int *n = &s_dir[vk - VK_LEFT_], was = *n > 0;
    *n += down ? 1 : -1;
    if (*n < 0) *n = 0;
    if (was == (*n > 0)) return;
    if (ov_asking() && down) ov_ask_key(vk);
    else if (mn_is_open() && down) { if (!s_capture) { key(vk); s_repeat = vk; s_repeat_at = rc_ticks() + 400; } }
    else if (!down) { ov_hold(vk, 0); if (s_repeat == vk) s_repeat = 0; }
    else ov_hold(vk, 1);
}
static void button(int b, int down) {
    if (b < 0 || b >= (int)sizeof s_down) return;
    if (!down) {
        int was = s_down[b];
        s_down[b] = 0;
        if (was & 0x80) arrow(was & 0x7f, 0); else if (was) action(was - 1, 0);
        return;
    }
    if (s_down[b]) return;
    if (s_capture) { bind(b); return; }
    int vk = b == SDL_CONTROLLER_BUTTON_DPAD_UP ? VK_UP_ : b == SDL_CONTROLLER_BUTTON_DPAD_DOWN ? VK_DOWN_ :
             b == SDL_CONTROLLER_BUTTON_DPAD_LEFT ? VK_LEFT_ : b == SDL_CONTROLLER_BUTTON_DPAD_RIGHT ? VK_RIGHT_ : 0;
    if (vk) { s_down[b] = (uint8_t)(0x80 | vk); arrow(vk, 1); return; }
    if (b == SDL_CONTROLLER_BUTTON_START) { ov_toggle(); return; }
    for (int i = 0; i < ACT_COUNT; i++) if (cfg.pad[i] == b) { s_down[b] = (uint8_t)(1 + i); action(i, 1); return; }
}
static void stick(int which, int axis_no, int v) {      /* as the arrows */
    static int held[2][2];
    int *h = &held[which][axis_no], neg = axis_no ? VK_UP_ : VK_LEFT_, pos = axis_no ? VK_DOWN_ : VK_RIGHT_;
    int now = v < -(*h < 0 ? 12000 : 18000) ? -1 : v > (*h > 0 ? 12000 : 18000) ? 1 : 0;
    if (now == *h) return;
    int was = *h;
    *h = now;
    if (was) arrow(was < 0 ? neg : pos, 0);
    if (now) arrow(now < 0 ? neg : pos, 1);
}
static float ax(int v) { float f = (float)v / 32767.0f; return f > -0.25f && f < 0.25f ? 0.0f : f; }
void mn_tick(void) {
    if (s_repeat && !mn_is_open()) s_repeat = 0;
    if (s_repeat && (int32_t)(rc_ticks() - s_repeat_at) >= 0) { s_repeat_at = rc_ticks() + 80; key(s_repeat); }
    ov_stick(cfg.stick ? s_ax : 0, cfg.stick ? s_ay : 0);
}
static int pc_action(SDL_Keycode k) {
    switch (k) {
    case SDLK_x: return ACT_CANCEL;
    case SDLK_b: return ACT_LOG;
    case SDLK_a: return ACT_AUTO;
    case SDLK_LCTRL: return ACT_HOLD;
    case SDLK_TAB: return ACT_SKIP;
    default: return -1;
    }
}
int mn_event(const SDL_Event *e) {
    static int fingers, two;
    switch (e->type) {
    case SDL_CONTROLLERDEVICEREMOVED:
        for (int b = 0; b < (int)sizeof s_down; b++) if (s_down[b]) button(b, 0);
        for (int i = 0; i < 4; i++) stick(i >> 1, i & 1, 0);
        s_ax = s_ay = 0;
        return 0;
    case SDL_CONTROLLERBUTTONDOWN: case SDL_CONTROLLERBUTTONUP: {
        int b = e->cbutton.button;
#ifdef __SWITCH__   /* SDL names buttons by Xbox position; the Switch's labels are the other way round */
        if (b <= SDL_CONTROLLER_BUTTON_Y) b ^= 1;
#endif
        button(b, e->type == SDL_CONTROLLERBUTTONDOWN);
        return 1;
    }
    case SDL_CONTROLLERAXISMOTION: {
        int a = e->caxis.axis, v = e->caxis.value;
        if (a == SDL_CONTROLLER_AXIS_TRIGGERLEFT || a == SDL_CONTROLLER_AXIS_TRIGGERRIGHT) {
            int b = a == SDL_CONTROLLER_AXIS_TRIGGERLEFT ? PAD_ZL : PAD_ZR;
            static uint8_t in[2];
            uint8_t *h = &in[b - PAD_ZL], now = v > (*h ? 10000 : 16000);
            if (now != *h) { *h = now; button(b, now); }
        } else if (a <= SDL_CONTROLLER_AXIS_LEFTY) {
            if (a == SDL_CONTROLLER_AXIS_LEFTX) s_ax = ax(v); else s_ay = ax(v);
            stick(0, a, cfg.stick && !mn_is_open() ? 0 : v);
        } else stick(1, a - SDL_CONTROLLER_AXIS_RIGHTX, v);
        return 1;
    }
    case SDL_KEYDOWN: case SDL_KEYUP: {
        SDL_Keycode k = e->key.keysym.sym;
        int down = e->type == SDL_KEYDOWN, act = pc_action(k);
        if (k == SDLK_F1) { if (down && !e->key.repeat) ov_toggle(); return 1; }
        if (act >= 0 && !(mn_is_open() && act != ACT_HOLD && act != ACT_CANCEL && act != ACT_LOG)) { if (!e->key.repeat) action(act, down); return 1; }
        if (!mn_is_open()) return down && !e->key.repeat && play_stop_skip();
        if (down) key(k == SDLK_LEFT ? VK_LEFT_ : k == SDLK_RIGHT ? VK_RIGHT_ : k == SDLK_UP ? VK_UP_ : k == SDLK_DOWN ? VK_DOWN_ :
                      k == SDLK_RETURN || k == SDLK_SPACE ? VK_OK : k == SDLK_BACKSPACE || k == SDLK_ESCAPE ? VK_ESC : 0);
        return 1;
    }
    case SDL_FINGERDOWN:
        if (++fingers == 2 && cfg.touch && !ov_is_open()) { two = 1; rc_drop_click(); if (!play_stop_skip()) { rc_rclick(1); rc_rclick(0); } }
        return 1;
    case SDL_FINGERUP: if (fingers > 0) fingers--; return 1;
    case SDL_MOUSEBUTTONDOWN: case SDL_MOUSEBUTTONUP: {
        int touch = e->button.which == SDL_TOUCH_MOUSEID, down = e->type == SDL_MOUSEBUTTONDOWN;
        static int swallow;
        if (touch && !cfg.touch) return 1;
        if (touch && down) two = 0;
        if (touch && !down && two) return 1;        /* the first of two fingers: they were the right button */
        if (!down && swallow) { swallow = 0; return 1; }
        if (!mn_is_open()) {
            if (down && play_stop_skip()) { swallow = 1; return 1; }
            return 0;
        }
        if (down) {
            int x, y;
            swallow = 1;
            if (e->button.button == SDL_BUTTON_RIGHT) { key(VK_ESC); return 1; }
            rc_mouse_at(e->button.x, e->button.y, &x, &y);
            click(x, y);
        }
        return 1;
    }
    case SDL_MOUSEMOTION: return (e->motion.which == SDL_TOUCH_MOUSEID && !cfg.touch) || mn_is_open();
    }
    return 0;
}
#else
typedef int lvnsx_menu_unused;
#endif
