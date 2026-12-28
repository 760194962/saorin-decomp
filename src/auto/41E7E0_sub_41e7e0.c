#include <windows.h>

// SYMBOL 0x40DC65 sub_40dc65
// SYMBOL 0x4126F6 sub_4126f6
// SYMBOL 0x41A693 sub_41a693
// SYMBOL 0x423BD0 sub_423bd0
// SYMBOL 0x423C3E sub_423c3e
// SYMBOL 0x424C2C sub_424c2c
// SYMBOL 0x427080 sub_427080
// SYMBOL 0x427142 sub_427142
// SYMBOL 0x427293 sub_427293
// SYMBOL 0x42733F sub_42733f
// SYMBOL 0x45A240 g_45a240
// SYMBOL 0x45A2C0 g_45a2c0
// SYMBOL 0x45A6E0 g_45a6e0
// SYMBOL 0x45AAF8 g_45aaf8
// SYMBOL 0x45AC9C g_45ac9c

int sub_40dc65();
int sub_4126f6();
int sub_41a693();
int sub_423bd0();
int sub_423c3e();
int sub_424c2c();
int sub_427080();
int sub_427142();
int sub_427293();
int sub_42733f();
extern int g_45a240;
extern int g_45a2c0;
extern int g_45a6e0;
extern int g_45aaf8;
extern int g_45ac9c;

// FUNCTION 0x41E7E0
int sub_41e7e0(void)
{
    if (!g_45ac9c || (!g_45a2c0 || (!g_45a6e0 || !g_45a240))) {
        return;
    }
    sub_423bd0();
    sub_4126f6(0, 0, 0, 0, g_45ac9c, g_45a2c0, 0);
    sub_427080();
    sub_427142();
    sub_40dc65();
    sub_427293();
    sub_42733f();
    sub_423c3e();
    sub_424c2c();
    if (g_45aaf8 == 1) {
        g_45aaf8 = 0;
        sub_41a693();
        g_45aaf8 = 0;
    }
}
