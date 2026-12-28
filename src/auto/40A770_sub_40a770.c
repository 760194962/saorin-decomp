#include <windows.h>

// SYMBOL 0x4072E4 sub_4072e4
// SYMBOL 0x411270 sub_411270
// SYMBOL 0x4112D1 sub_4112d1
// SYMBOL 0x411342 sub_411342
// SYMBOL 0x41148D sub_41148d
// SYMBOL 0x41150D sub_41150d
// SYMBOL 0x4115BF sub_4115bf
// SYMBOL 0x4117BC sub_4117bc
// SYMBOL 0x420784 sub_420784
// SYMBOL 0x423C3E sub_423c3e
// SYMBOL 0x424C2C sub_424c2c
// SYMBOL 0x429940 sub_429940
// SYMBOL 0x45A218 g_45a218
// SYMBOL 0x45A264 g_45a264
// SYMBOL 0x45A6F0 g_45a6f0
// SYMBOL 0x45AAF4 g_45aaf4
// SYMBOL 0x45B288 g_45b288

int sub_4072e4();
int sub_411270();
int sub_4112d1();
int sub_411342();
int sub_41148d();
int sub_41150d();
int sub_4115bf();
int sub_4117bc();
int sub_420784();
int sub_423c3e();
int sub_424c2c();
int sub_429940();
extern int g_45a218;
extern int g_45a264;
extern int g_45a6f0;
extern int g_45aaf4;
extern int g_45b288;

// FUNCTION 0x40A770
int sub_40a770(void)
{
    if (!g_45a218 || (!g_45b288 || (!g_45a264 || !g_45aaf4))) {
        return;
    }
    sub_411270();
    sub_429940();
    sub_4112d1();
    sub_411342();
    sub_4117bc();
    sub_41150d(g_45a6f0);
    sub_4115bf();
    sub_41148d();
    sub_4072e4();
    sub_420784();
    sub_423c3e();
    sub_424c2c();
}
