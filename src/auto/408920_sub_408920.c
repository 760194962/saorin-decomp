#include <windows.h>

// SYMBOL 0x408D31 sub_408d31
// SYMBOL 0x409820 sub_409820
// SYMBOL 0x4098CC sub_4098cc
// SYMBOL 0x409F95 sub_409f95
// SYMBOL 0x40A770 sub_40a770
// SYMBOL 0x40FB42 sub_40fb42
// SYMBOL 0x4123DA sub_4123da
// SYMBOL 0x41B648 sub_41b648
// SYMBOL 0x41B823 sub_41b823
// SYMBOL 0x41BEF1 sub_41bef1
// SYMBOL 0x41BF07 sub_41bf07
// SYMBOL 0x423610 sub_423610
// SYMBOL 0x423BD0 sub_423bd0
// SYMBOL 0x424C2C sub_424c2c
// SYMBOL 0x426448 sub_426448
// SYMBOL 0x4265B4 sub_4265b4
// SYMBOL 0x4563E0 g_4563e0
// SYMBOL 0x456418 g_456418
// SYMBOL 0x45641C g_45641c
// SYMBOL 0x45A214 g_45a214
// SYMBOL 0x45A218 g_45a218
// SYMBOL 0x45AB10 g_45ab10
// SYMBOL 0x45AB14 g_45ab14
// SYMBOL 0x45AB18 g_45ab18
// SYMBOL 0x45AB1C g_45ab1c
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45B280 g_45b280
// SYMBOL 0x45B288 g_45b288

int sub_408d31();
int sub_409820();
int sub_4098cc();
int sub_409f95();
int sub_40a770();
int sub_40fb42();
int sub_4123da();
int sub_41b648();
int sub_41b823();
int sub_41bef1();
int sub_41bf07();
int sub_423610();
int sub_423bd0();
int sub_424c2c();
int sub_426448();
int sub_4265b4();
extern int g_4563e0;
extern int g_456418;
extern int g_45641c;
extern int g_45a214;
extern int g_45a218;
extern int g_45ab10;
extern int g_45ab14;
extern int g_45ab18;
extern int g_45ab1c;
extern int g_45ab74;
extern int g_45b280;
extern int g_45b288;

// FUNCTION 0x408920
int sub_408920(void)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    unsigned char f;

    g_456418 = 8;
    g_4563e0 = 0;
    g_45641c = 1;
    a = 0;
    d = 0;
    sub_4098cc(5);
    sub_423bd0();
    sub_424c2c();
    if (g_45b288) {
        sub_41b823();
        a = 1;
    }
    if (sub_423610("saorin01.pak", "saotcha.spr", 1, (int)&g_45ab10)) {
        g_45ab14 = GlobalLock(g_45ab10);
    }
    if (sub_423610("saorin01.pak", "saotcha.cip", 1, (int)&g_45ab10 + 8)) {
        g_45ab1c = GlobalLock(g_45ab18);
    }
    sub_40fb42("saorin01.pak", "saotcha.c16");
    if (sub_423610("saorin01.pak", "saorogo.mpi", 1, (int)&g_45a214)) {
        g_45a218 = GlobalLock(g_45a214);
    }
    if (sub_423610("saorin01.pak", "saorogo.cip", 1, (int)&g_45b280)) {
        g_45b288 = GlobalLock(g_45b280);
    }
    sub_40fb42("saorin01.pak", "saorogo.c16");
    sub_409f95();
    sub_4098cc(0);
    sub_408d31();
    sub_409820(5);
    sub_4265b4(0);
    sub_41bef1((int)&p);
    while (1) {
        sub_426448((int)&e, (int)&c, (int)&f);
        if (f & 16) {
            d = 1;
            break;
        }
        if (f & 32) {
            d = 1;
            break;
        }
        if (g_45ab74 == 9) {
            d = 1;
            break;
        }
        if (sub_41bf07(p, 2000) == 1) {
            break;
        }
        sub_408d31();
    }
    if (!d) {
        for (b = 0; b <= 32; b++) {
            sub_426448((int)&e, (int)&c, (int)&f);
            if (f & 16) {
                g_456418 = 0;
                d = 1;
                break;
            }
            if (f & 32) {
                g_456418 = 0;
                d = 1;
                break;
            }
            if (g_45ab74 == 9) {
                g_456418 = 0;
                d = 1;
                break;
            }
            sub_408d31();
            if ((b & 3) == 1) {
                g_456418--;
            }
        }
    } else {
        g_456418 = 0;
    }
    sub_408d31();
    g_4563e0 = 1;
    g_45641c = 1;
    sub_4265b4(0);
    while (1) {
        sub_426448((int)&e, (int)&c, (int)&f);
        if (f & 16) {
            break;
        }
        if (f & 32) {
            break;
        }
        if (g_45ab74 == 9) {
            break;
        }
        sub_408d31();
    }
    sub_4098cc(5);
    sub_423bd0();
    sub_424c2c();
    sub_4123da((int)&g_45ab10);
    if (g_45a214) {
        GlobalUnlock(g_45a214);
        GlobalFree(g_45a214);
        g_45a214 = 0;
        g_45a218 = 0;
    }
    if (g_45b280) {
        GlobalUnlock(g_45b280);
        GlobalFree(g_45b280);
        g_45b280 = 0;
        g_45b288 = 0;
    }
    if (a == 1) {
        sub_41b648();
        sub_4098cc(0);
        sub_40a770();
        sub_409820(5);
    }
}
