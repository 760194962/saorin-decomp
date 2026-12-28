#include <windows.h>

// SYMBOL 0x409820 sub_409820
// SYMBOL 0x4098CC sub_4098cc
// SYMBOL 0x409F95 sub_409f95
// SYMBOL 0x40A770 sub_40a770
// SYMBOL 0x40FB42 sub_40fb42
// SYMBOL 0x41B648 sub_41b648
// SYMBOL 0x41B823 sub_41b823
// SYMBOL 0x4205A0 sub_4205a0
// SYMBOL 0x420A42 sub_420a42
// SYMBOL 0x423610 sub_423610
// SYMBOL 0x423BD0 sub_423bd0
// SYMBOL 0x424C2C sub_424c2c
// SYMBOL 0x426CC6 sub_426cc6
// SYMBOL 0x426E13 sub_426e13
// SYMBOL 0x42863D sub_42863d
// SYMBOL 0x428721 sub_428721
// SYMBOL 0x45A730 g_45a730
// SYMBOL 0x45A758 g_45a758
// SYMBOL 0x45AB70 g_45ab70
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45B270 g_45b270
// SYMBOL 0x45CEF0 g_45cef0
// SYMBOL 0x45CEF4 g_45cef4
// SYMBOL 0x45CEF8 g_45cef8

int sub_409820();
int sub_4098cc();
int sub_409f95();
int sub_40a770();
int sub_40fb42();
int sub_41b648();
int sub_41b823();
int sub_4205a0();
int sub_420a42();
int sub_423610();
int sub_423bd0();
int sub_424c2c();
int sub_426cc6();
int sub_426e13();
int sub_42863d();
int sub_428721();
extern int g_45a730;
extern int g_45a758;
extern int g_45ab70;
extern int g_45ab74;
extern int g_45b270;
extern int g_45cef0;
extern int g_45cef4;
extern int g_45cef8;

// FUNCTION 0x4269A0
int sub_4269a0(int a1)
{
    int p;
    int a;

    g_45ab74 = 11;
    sub_4098cc(5);
    sub_423bd0();
    sub_424c2c();
    sub_41b823();
    if (sub_423610("saorin01.pak", "saomanu.mpi", 1, (int)&g_45b270)) {
        g_45a758 = GlobalLock(g_45b270);
    }
    if (sub_423610("saorin01.pak", "saomanu.cip", 1, (int)&g_45ab70)) {
        g_45a730 = GlobalLock(g_45ab70);
    }
    sub_40fb42("saorin01.pak", "saomanu.c16");
    sub_40fb42("saorin01.pak", "saosys.c16");
    sub_409f95();
    sub_4098cc(0);
    sub_42863d(640, 480, 0);
    g_45cef4 = 0;
    g_45cef8 = 0;
    g_45cef0 = 1;
    sub_426cc6();
    sub_409820(5);
    sub_426e13(0, 10, 10, 1);
    switch (a1) {
    case 0:
        p = 1;
        for (a = 10; a <= 15; a++) {
            if (sub_426e13(a, 10, 10, 1) == 1) {
                if (a > 10) {
                    a -= 2;
                } else {
                    a--;
                }
            }
        }
        break;
    case 1:
        p = 3;
        for (a = 1; a <= 6; a++) {
            if (sub_426e13(a, 10, 10, 1) == 1) {
                if (a > 1) {
                    a -= 2;
                } else {
                    a--;
                }
            }
        }
        break;
    case 2:
        p = 4;
        for (a = 20; a <= 27; a++) {
            if (sub_426e13(a, 10, 10, 1) == 1) {
                if (a > 20) {
                    a -= 2;
                } else {
                    a--;
                }
            }
        }
        break;
    }
    if (g_45b270) {
        GlobalUnlock(g_45b270);
        GlobalFree(g_45b270);
        g_45b270 = 0;
        g_45a758 = 0;
    }
    if (g_45ab70) {
        GlobalUnlock(g_45ab70);
        GlobalFree(g_45ab70);
        g_45ab70 = 0;
        g_45a730 = 0;
    }
    sub_4098cc(5);
    sub_423bd0();
    sub_424c2c();
    sub_428721(0);
    sub_41b648();
    sub_4205a0();
    sub_420a42(p);
    sub_4098cc(0);
    sub_40a770();
    sub_409820(5);
    g_45ab74 = 10;
}
