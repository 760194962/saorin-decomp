#include <windows.h>

int cd_loop_off();
int cd_loop_on();
int font_choose();
int wave_off();
int wave_on();
int window_center();

extern int g_hwnd;
extern int g_card_review;
extern int g_money;
extern int g_redraw;
extern int g_card_point_rule;
extern int g_race_review;
extern int g_state;
extern int g_bets[];

// FUNCTION 0x40E960
int on_char(char a1)
{
    if (a1 == 27) {
    }
    if (a1 == 122) {
    }
    if (a1 == 120) {
    }
    if (a1 == 99) {
    }
    if (a1 == 118) {
    }
    if (a1 == 98) {
    }
    if (a1 == 110) {
    }
    if (a1 == 109) {
    }
    if (a1 == 97) {
    }
}

// さおりんと一緒
// さおりんと一緒を終了しますか？
// 効果音
// 効果音
// 効果音
// 曲
// 曲
// 曲
// 生ハム
// 持ち金を初期化します。
// ポイント制
// ポイント制
// ポイント制
// FUNCTION 0x40E9E0
int on_command(int a1)
{
    int p;
    int a;

    switch (a1 & 65535) {
    case 40006:
        font_choose();
        g_redraw = 1;
        return;
    case 40001:
        return window_center();
    case 40003:
        if (g_state == 11) {
            g_state = 9;
        } else if (MessageBoxA(g_hwnd, "\x82\xb3\x82\xa8\x82\xe8\x82\xf1\x82\xc6\x88\xea\x8f\x8f\x82\xf0\x8fI\x97\xb9\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81H", "\x82\xb3\x82\xa8\x82\xe8\x82\xf1\x82\xc6\x88\xea\x8f\x8f", 1) == 1) {
            g_state = 9;
        }
        return;
    case 40004:
        p = GetMenu(g_hwnd);
        if (GetMenuState(p, 40004, 0) & 8) {
            ModifyMenuA(p, 40004, 0, 40004, "\x8c\xf8\x89\xca\x89\xb9");
            wave_off();
        } else {
            ModifyMenuA(p, 40004, 8, 40004, "\x8c\xf8\x89\xca\x89\xb9");
            wave_on();
        }
        return;
    case 40005:
        p = GetMenu(g_hwnd);
        if (GetMenuState(p, 40005, 0) & 8) {
            ModifyMenuA(p, 40005, 0, 40005, "\x8b\xc8");
            cd_loop_off(g_hwnd);
        } else {
            ModifyMenuA(p, 40005, 8, 40005, "\x8b\xc8");
            cd_loop_on();
        }
        return;
    case 40002:
        if (MessageBoxA(g_hwnd, "\x8e\x9d\x82\xbf\x8b\xe0\x82\xf0\x8f\x89\x8a\xfa\x89\xbb\x82\xb5\x82\xdc\x82\xb7\x81" "B", "\x90\xb6\x83n\x83\x80", 1) == 1) {
            g_redraw = 1;
            g_money = 100;
            for (a = 0; a < 10; a++) {
                g_bets[a * 2] = 0;
            }
        }
        return;
    case 40008:
        g_race_review = 1;
        g_redraw = 1;
        return;
    case 40007:
        p = GetMenu(g_hwnd);
        if (GetMenuState(p, 40007, 0) & 8) {
            ModifyMenuA(p, 40007, 0, 40007, "\x83|\x83" "C\x83\x93\x83g\x90\xa7");
            g_card_point_rule = 0;
        } else {
            ModifyMenuA(p, 40007, 8, 40007, "\x83|\x83" "C\x83\x93\x83g\x90\xa7");
            g_card_point_rule = 1;
        }
        g_redraw = 1;
        return;
    case 40009:
        g_card_review = 1;
        g_redraw = 1;
        return;
    }
}

// FUNCTION 0x40ECB7
int nop_40ecb7(void)
{
}

// FUNCTION 0x40ECC2
int nop_40ecc2(void)
{
}
