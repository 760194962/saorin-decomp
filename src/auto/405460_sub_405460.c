// メッセージ
// ＣＤオーディオが使用できないため、音楽は演奏されません。 音楽を演奏する場合は、他のＣＤを使用しているプログラムを 終了してください。
// メッセージ
// ＣＤオーディオが使用できないため、音楽は演奏されません。 音楽を演奏する場合は、他のＣＤを使用しているプログラムを 終了してください。
#include <windows.h>

// SYMBOL 0x405532 sub_405532
// SYMBOL 0x4055FC sub_4055fc
// SYMBOL 0x455DB8 g_455db8
// SYMBOL 0x455DC8 g_455dc8
// SYMBOL 0x455DCC g_455dcc
// SYMBOL 0x456278 g_cd_loop
// SYMBOL 0x45627C g_cd_dev
// SYMBOL 0x456280 g_music_on
// SYMBOL 0x456288 g_456288
// SYMBOL 0x45628C g_45628c
// SYMBOL 0x459EBC g_459ebc

int sub_405532();
int sub_4055fc();
extern int g_455db8;
extern int g_455dc8[];
extern int g_455dcc[];
extern int g_cd_loop;
extern int g_cd_dev;
extern int g_music_on;
extern int g_456288;
extern int g_45628c;
extern int g_459ebc;

// FUNCTION 0x405460
int sub_405460(int a1)
{
    int p;
    int a;

    g_cd_dev = 0;
    g_455db8 = 0;
    g_cd_loop = 1;
    g_music_on = 1;
    for (a = 0; a < 30; a++) {
        g_455dc8[a * 10] = 0;
        g_455dcc[a * 10] = 0;
    }
    g_456288 = 0;
    g_45628c = 0;
    p = sub_405532(a1);
    if (p) {
        MessageBoxA(g_459ebc, "\x82" "b\x82" "c\x83I\x81[\x83" "f\x83" "B\x83I\x82\xaa\x8eg\x97p\x82\xc5\x82\xab\x82\xc8\x82\xa2\x82\xbd\x82\xdf\x81" "A\x89\xb9\x8ay\x82\xcd\x89\x89\x91t\x82\xb3\x82\xea\x82\xdc\x82\xb9\x82\xf1\x81" "B\n\x89\xb9\x8ay\x82\xf0\x89\x89\x91t\x82\xb7\x82\xe9\x8f\xea\x8d\x87\x82\xcd\x81" "A\x91\xbc\x82\xcc\x82" "b\x82" "c\x82\xf0\x8eg\x97p\x82\xb5\x82\xc4\x82\xa2\x82\xe9\x83v\x83\x8d\x83O\x83\x89\x83\x80\x82\xf0\n\x8fI\x97\xb9\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81" "B", "\x83\x81\x83" "b\x83Z\x81[\x83W", 0);
    }
    p |= sub_4055fc(a1);
    return p;
}
