// うっうっうっ・・・、ひっく、ひっく
// うっうっうっ・・・、ひっく、ひっく
// うっうっうっ・・・、ひっく、ひっく
// %d回も叩くなんてひどいよう。
#include <windows.h>

// SYMBOL 0x407046 sub_407046
// SYMBOL 0x4070F9 sub_4070f9
// SYMBOL 0x4072E4 sub_4072e4
// SYMBOL 0x409820 sub_409820
// SYMBOL 0x4098CC sub_4098cc
// SYMBOL 0x410BD7 sub_410bd7
// SYMBOL 0x410BF9 sub_410bf9
// SYMBOL 0x41F7D0 str_printf
// SYMBOL 0x423BD0 sub_423bd0
// SYMBOL 0x423C3E sub_423c3e
// SYMBOL 0x424C2C sub_424c2c
// SYMBOL 0x424CC2 sub_424cc2
// SYMBOL 0x426448 sub_426448
// SYMBOL 0x4265B4 sub_4265b4
// SYMBOL 0x427880 sub_427880
// SYMBOL 0x45A2B4 g_45a2b4
// SYMBOL 0x45C930 g_45c930
// SYMBOL 0x45C934 g_45c934
// SYMBOL 0x45C938 g_45c938
// SYMBOL 0x45C93C g_45c93c

int sub_407046();
int sub_4070f9();
int sub_4072e4();
int sub_409820();
int sub_4098cc();
int sub_410bd7();
int sub_410bf9();
int str_printf();
int sub_423bd0();
int sub_423c3e();
int sub_424c2c();
int sub_424cc2();
int sub_426448();
int sub_4265b4();
int sub_427880();
extern int g_45a2b4;
extern int g_45c930;
extern int g_45c934;
extern int g_45c938;
extern int g_45c93c;

// FUNCTION 0x407B43
int sub_407b43(int a1)
{
    int p[13];
    int a[13];
    int b;
    int c;
    unsigned char d;

    sub_410bd7();
    sub_4098cc(10);
    sub_423bd0();
    sub_424c2c();
    str_printf((int)p, "brkcg%03d.grp", a1);
    sub_407046("breakdwn.pak", (int)p, 0);
    g_45c934 = 1;
    g_45c930 = 1;
    g_45c938 = 0;
    g_45c93c = 0;
    sub_4098cc(0);
    sub_4072e4();
    if (a1 == 1) {
        if (g_45a2b4 > 0) {
            if (g_45a2b4 >= 100) {
                sub_427880("\x82\xa4\x82\xc1\x82\xa4\x82\xc1\x82\xa4\x82\xc1\x81" "E\x81" "E\x81" "E\x81" "A\x82\xd0\x82\xc1\x82\xad\x81" "A\x82\xd0\x82\xc1\x82\xad", 20, 30, 71, 73, 32);
            } else {
                str_printf((int)a, "%d\x89\xf1\x82\xe0\x92@\x82\xad\x82\xc8\x82\xf1\x82\xc4\x82\xd0\x82\xc7\x82\xa2\x82\xe6\x82\xa4\x81" "B", g_45a2b4);
                sub_427880((int)a, 20, 30, 71, 73, 32);
            }
        }
    }
    sub_423c3e();
    sub_424c2c();
    sub_409820(10);
    sub_4265b4(0);
    while (1) {
        sub_426448((int)&c, (int)&b, (int)&d);
        if (d & 32) {
            break;
        }
    }
    if (a1 == 1 && g_45a2b4 > 0) {
        sub_424cc2("BONUSCGX.bmp");
    } else {
        str_printf((int)p, "BONUSCG%d.bmp", a1 + 1);
        sub_424cc2((int)p);
    }
    sub_4070f9(0);
    sub_4098cc(10);
    sub_423bd0();
    sub_424c2c();
    sub_410bf9();
    sub_4098cc(0);
}
