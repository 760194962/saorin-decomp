#include <windows.h>

// SYMBOL 0x404D00 sub_404d00
// SYMBOL 0x404D5B sub_404d5b
// SYMBOL 0x404EBE sub_404ebe
// SYMBOL 0x405033 race_money_load
// SYMBOL 0x40509E race_money_save
// SYMBOL 0x409820 sub_409820
// SYMBOL 0x4098CC sub_4098cc
// SYMBOL 0x40DB80 sub_40db80
// SYMBOL 0x40DC26 sub_40dc26
// SYMBOL 0x40DD10 sub_40dd10
// SYMBOL 0x40DDE8 sub_40dde8
// SYMBOL 0x40DEC0 sub_40dec0
// SYMBOL 0x41797E sub_41797e
// SYMBOL 0x419DF2 sub_419df2
// SYMBOL 0x419FE5 sub_419fe5
// SYMBOL 0x41A197 sub_41a197
// SYMBOL 0x41A230 sub_41a230
// SYMBOL 0x41A266 sub_41a266
// SYMBOL 0x41E7E0 sub_41e7e0
// SYMBOL 0x41E890 sub_41e890
// SYMBOL 0x423BD0 sub_423bd0
// SYMBOL 0x424C2C sub_424c2c
// SYMBOL 0x429D30 sub_429d30
// SYMBOL 0x45AAF8 g_45aaf8
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45ABC8 g_45abc8
// SYMBOL 0x45ACAC g_45acac

int sub_404d00();
int sub_404d5b();
int sub_404ebe();
int race_money_load();
int race_money_save();
int sub_409820();
int sub_4098cc();
int sub_40db80();
int sub_40dc26();
int sub_40dd10();
int sub_40dde8();
int sub_40dec0();
int sub_41797e();
int sub_419df2();
int sub_419fe5();
int sub_41a197();
int sub_41a230();
int sub_41a266();
int sub_41e7e0();
int sub_41e890();
int sub_423bd0();
int sub_424c2c();
int sub_429d30();
extern int g_45aaf8;
extern int g_45ab74;
extern int g_45abc8;
extern int g_45acac;

// FUNCTION 0x419CB0
int sub_419cb0(void)
{
    sub_41797e(1);
    sub_404d00();
    sub_404d5b();
    race_money_load();
    sub_40db80();
    sub_4098cc(0);
    g_45acac = 0;
    g_45abc8 = 0;
    g_45aaf8 = 0;
    while (1) {
        if (g_45ab74 == 9) {
            break;
        }
        sub_419df2();
        sub_419fe5();
        sub_40dd10();
        sub_40dde8();
        sub_40dec0();
        if (g_45ab74 == 9) {
            break;
        }
        sub_41e7e0();
        sub_409820(5);
        sub_429d30();
        if (g_45ab74 == 9) {
            break;
        }
        sub_41a197();
        if (g_45ab74 == 9) {
            break;
        }
        sub_41e890();
        if (g_45ab74 == 9) {
            break;
        }
        sub_41a230();
        if (g_45ab74 == 9) {
            break;
        }
        sub_41a266();
        if (g_45ab74 == 9) {
            break;
        }
        sub_4098cc(5);
    }
    sub_4098cc(5);
    sub_423bd0();
    sub_424c2c();
    race_money_save();
    sub_40dc26();
    sub_404ebe();
}
