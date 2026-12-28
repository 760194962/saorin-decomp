// 生ハムレース
// ボーナスＣＧはまだ見ることができません。
// 生ハムレース
// ボーナスＣＧはまだ見ることができません。
#include <windows.h>

// SYMBOL 0x402489 file_size
// SYMBOL 0x407046 sub_407046
// SYMBOL 0x4070F9 sub_4070f9
// SYMBOL 0x4072E4 sub_4072e4
// SYMBOL 0x409820 sub_409820
// SYMBOL 0x4098CC sub_4098cc
// SYMBOL 0x410BD7 sub_410bd7
// SYMBOL 0x410BF9 sub_410bf9
// SYMBOL 0x41E7E0 sub_41e7e0
// SYMBOL 0x41F7D0 str_printf
// SYMBOL 0x423BD0 sub_423bd0
// SYMBOL 0x423C3E sub_423c3e
// SYMBOL 0x424C2C sub_424c2c
// SYMBOL 0x426448 sub_426448
// SYMBOL 0x4265B4 sub_4265b4
// SYMBOL 0x459EBC g_459ebc
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45C930 g_45c930
// SYMBOL 0x45C934 g_45c934
// SYMBOL 0x45C938 g_45c938
// SYMBOL 0x45C93C g_45c93c

int file_size();
int sub_407046();
int sub_4070f9();
int sub_4072e4();
int sub_409820();
int sub_4098cc();
int sub_410bd7();
int sub_410bf9();
int sub_41e7e0();
int str_printf();
int sub_423bd0();
int sub_423c3e();
int sub_424c2c();
int sub_426448();
int sub_4265b4();
extern int g_459ebc;
extern int g_45ab74;
extern int g_45c930;
extern int g_45c934;
extern int g_45c938;
extern int g_45c93c;

// FUNCTION 0x41A693
int sub_41a693(void)
{
    int p[13];
    int a;
    int b;
    int c;
    unsigned char d;

    str_printf((int)p, "BONUSCG%d.bmp", 3);
    if (file_size((int)p) == -1) {
        return MessageBoxA(g_459ebc, "\x83{\x81[\x83i\x83X\x82" "b\x82" "f\x82\xcd\x82\xdc\x82\xbe\x8c\xa9\x82\xe9\x82\xb1\x82\xc6\x82\xaa\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\x81" "B", "\x90\xb6\x83n\x83\x80\x83\x8c\x81[\x83X", 0);
    }
    sub_410bd7();
    for (a = 0; a < 3; a++) {
        str_printf((int)p, "BONUSCG%d.bmp", a + 3);
        if (file_size((int)p) == -1) {
            break;
        }
        sub_4098cc(5);
        sub_423bd0();
        sub_424c2c();
        if (g_45ab74 == 9) {
            break;
        }
        str_printf((int)p, "namcg%03d.grp", a);
        sub_407046("namahamu.pak", (int)p, 0);
        g_45c934 = 1;
        g_45c930 = 1;
        g_45c938 = 0;
        g_45c93c = 0;
        sub_4098cc(0);
        sub_4072e4();
        sub_423c3e();
        sub_424c2c();
        sub_409820(5);
        sub_4265b4(0);
        while (1) {
            if (g_45ab74 == 9) {
                break;
            }
            sub_426448((int)&c, (int)&b, (int)&d);
            if (d & 32) {
                break;
            }
        }
    }
    sub_4070f9(0);
    sub_4098cc(10);
    sub_423bd0();
    sub_424c2c();
    sub_410bf9();
    sub_4098cc(0);
    sub_41e7e0();
    sub_409820(10);
    sub_4265b4(0);
}
