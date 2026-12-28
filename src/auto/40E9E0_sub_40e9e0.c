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
#include <windows.h>

// SYMBOL 0x405B21 cd_loop_on
// SYMBOL 0x405B36 cd_loop_off
// SYMBOL 0x40619C music_on
// SYMBOL 0x4061B1 music_off
// SYMBOL 0x406792 sub_406792
// SYMBOL 0x41ADEC sub_41adec
// SYMBOL 0x459EBC g_459ebc
// SYMBOL 0x45A29C g_45a29c
// SYMBOL 0x45A2B8 g_money
// SYMBOL 0x45A76C g_45a76c
// SYMBOL 0x45A774 g_45a774
// SYMBOL 0x45AAF8 g_45aaf8
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45AE14 g_bets

int cd_loop_on();
int cd_loop_off();
int music_on();
int music_off();
int sub_406792();
int sub_41adec();
extern int g_459ebc;
extern int g_45a29c;
extern int g_money;
extern int g_45a76c;
extern int g_45a774;
extern int g_45aaf8;
extern int g_45ab74;
extern int g_bets[];

// FUNCTION 0x40E9E0
int sub_40e9e0(int a1)
{
    int p;
    int a;

    switch (a1 & 65535) {
    case 40006:
        sub_406792();
        g_45a76c = 1;
        return;
    case 40001:
        return sub_41adec();
    case 40003:
        if (g_45ab74 == 11) {
            g_45ab74 = 9;
        } else if (MessageBoxA(g_459ebc, "\x82\xb3\x82\xa8\x82\xe8\x82\xf1\x82\xc6\x88\xea\x8f\x8f\x82\xf0\x8fI\x97\xb9\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81H", "\x82\xb3\x82\xa8\x82\xe8\x82\xf1\x82\xc6\x88\xea\x8f\x8f", 1) == 1) {
            g_45ab74 = 9;
        }
        return;
    case 40004:
        p = GetMenu(g_459ebc);
        if (GetMenuState(p, 40004, 0) & 8) {
            ModifyMenuA(p, 40004, 0, 40004, "\x8c\xf8\x89\xca\x89\xb9");
            music_off();
        } else {
            ModifyMenuA(p, 40004, 8, 40004, "\x8c\xf8\x89\xca\x89\xb9");
            music_on();
        }
        return;
    case 40005:
        p = GetMenu(g_459ebc);
        if (GetMenuState(p, 40005, 0) & 8) {
            ModifyMenuA(p, 40005, 0, 40005, "\x8b\xc8");
            cd_loop_off(g_459ebc);
        } else {
            ModifyMenuA(p, 40005, 8, 40005, "\x8b\xc8");
            cd_loop_on();
        }
        return;
    case 40002:
        if (MessageBoxA(g_459ebc, "\x8e\x9d\x82\xbf\x8b\xe0\x82\xf0\x8f\x89\x8a\xfa\x89\xbb\x82\xb5\x82\xdc\x82\xb7\x81" "B", "\x90\xb6\x83n\x83\x80", 1) == 1) {
            g_45a76c = 1;
            g_money = 100;
            for (a = 0; a < 10; a++) {
                g_bets[a * 2] = 0;
            }
        }
        return;
    case 40008:
        g_45aaf8 = 1;
        g_45a76c = 1;
        return;
    case 40007:
        p = GetMenu(g_459ebc);
        if (GetMenuState(p, 40007, 0) & 8) {
            ModifyMenuA(p, 40007, 0, 40007, "\x83|\x83" "C\x83\x93\x83g\x90\xa7");
            g_45a774 = 0;
        } else {
            ModifyMenuA(p, 40007, 8, 40007, "\x83|\x83" "C\x83\x93\x83g\x90\xa7");
            g_45a774 = 1;
        }
        g_45a76c = 1;
        return;
    case 40009:
        g_45a29c = 1;
        g_45a76c = 1;
        return;
    }
}
