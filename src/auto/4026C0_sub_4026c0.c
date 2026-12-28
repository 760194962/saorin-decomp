#include <windows.h>

// SYMBOL 0x4040C4 sub_4040c4
// SYMBOL 0x404132 sub_404132
// SYMBOL 0x4041C9 sub_4041c9
// SYMBOL 0x4041F5 sub_4041f5
// SYMBOL 0x40425D sub_40425d
// SYMBOL 0x4042F1 sub_4042f1
// SYMBOL 0x40586A sub_40586a
// SYMBOL 0x4059B6 cd_stop
// SYMBOL 0x407046 sub_407046
// SYMBOL 0x4070F9 sub_4070f9
// SYMBOL 0x409820 sub_409820
// SYMBOL 0x4098CC sub_4098cc
// SYMBOL 0x409F95 sub_409f95
// SYMBOL 0x40A770 sub_40a770
// SYMBOL 0x40FB42 sub_40fb42
// SYMBOL 0x41B648 sub_41b648
// SYMBOL 0x41B823 sub_41b823
// SYMBOL 0x41BEF1 sub_41bef1
// SYMBOL 0x41F7D0 str_printf
// SYMBOL 0x4205A0 sub_4205a0
// SYMBOL 0x420745 sub_420745
// SYMBOL 0x420A42 sub_420a42
// SYMBOL 0x420C96 sub_420c96
// SYMBOL 0x423BD0 sub_423bd0
// SYMBOL 0x424C2C sub_424c2c
// SYMBOL 0x42863D sub_42863d
// SYMBOL 0x428721 sub_428721
// SYMBOL 0x459EBC g_459ebc
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45C930 g_45c930
// SYMBOL 0x45C934 g_45c934
// SYMBOL 0x45C938 g_45c938
// SYMBOL 0x45C93C g_45c93c
// SYMBOL 0x45CEF0 g_45cef0
// SYMBOL 0x45CEF4 g_45cef4
// SYMBOL 0x45CEF8 g_45cef8

int sub_4040c4();
int sub_404132();
int sub_4041c9();
int sub_4041f5();
int sub_40425d();
int sub_4042f1();
int sub_40586a();
int cd_stop();
int sub_407046();
int sub_4070f9();
int sub_409820();
int sub_4098cc();
int sub_409f95();
int sub_40a770();
int sub_40fb42();
int sub_41b648();
int sub_41b823();
int sub_41bef1();
int str_printf();
int sub_4205a0();
int sub_420745();
int sub_420a42();
int sub_420c96();
int sub_423bd0();
int sub_424c2c();
int sub_42863d();
int sub_428721();
extern int g_459ebc;
extern int g_45ab74;
extern int g_45c930;
extern int g_45c934;
extern int g_45c938;
extern int g_45c93c;
extern int g_45cef0;
extern int g_45cef4;
extern int g_45cef8;

// FUNCTION 0x4026C0
int sub_4026c0(int a1)
{
    int p;
    int a;
    int b[13];
    int c;
    int d;
    int e;

    g_45ab74 = 11;
    switch (a1) {
    case 0:
        c = 10;
        e = 17;
        for (d = 220; d <= 224; d++) {
            sub_420c96(d);
        }
        break;
    case 1:
        c = 6;
        e = 18;
        for (d = 225; d <= 228; d++) {
            sub_420c96(d);
        }
        break;
    case 2:
        c = 11;
        e = 19;
        for (d = 229; d <= 232; d++) {
            sub_420c96(d);
        }
        break;
    case 3:
        c = 0;
        e = 20;
        for (d = 233; d <= 235; d++) {
            sub_420c96(d);
        }
        break;
    }
    if (g_45ab74 == 9) {
        g_45ab74 = 10;
        return;
    }
    sub_4098cc(5);
    sub_423bd0();
    sub_424c2c();
    sub_420745();
    sub_41b823();
    cd_stop(g_459ebc);
    sub_40fb42("saorin01.pak", "saosys.c16");
    sub_409f95();
    sub_42863d(640, 480, 0);
    g_45cef4 = 0;
    g_45cef8 = 0;
    g_45cef0 = 1;
    str_printf((int)b, "song%03d.grp", c);
    sub_407046("saorin05.pak", (int)b, 0);
    g_45c934 = 1;
    g_45c930 = 1;
    g_45c938 = 0;
    g_45c93c = 40;
    sub_4098cc(0);
    sub_404132();
    sub_40586a(g_459ebc, e);
    sub_41bef1((int)&a);
    sub_409820(5);
    switch (a1) {
    case 0:
        sub_4041f5(150, 230, 160, 0);
        sub_4041f5(154, 340, 360, 0);
        p = 3500;
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(0, 20, 380, 1);
        sub_4040c4(p, a);
        p = 16460;
        sub_40425d(1, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(2, 20, 380, 1);
        sub_4040c4(p, a);
        p = 29420;
        sub_40425d(3, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(4, 20, 380, 1);
        sub_4040c4(p, a);
        p = 42380;
        sub_40425d(5, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(6, 20, 380, 1);
        sub_4040c4(p, a);
        p = 55340;
        sub_40425d(7, 20, 380);
        sub_4042f1(9);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(8, 20, 380, 1);
        sub_4040c4(p, a);
        p = 68300;
        sub_40425d(9, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(10, 20, 380, 1);
        sub_4040c4(p, a);
        p = 81260;
        sub_40425d(11, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(12, 20, 380, 1);
        sub_4040c4(p, a);
        p = 94220;
        sub_40425d(13, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(14, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x1a2ac;
        sub_40425d(15, 20, 380);
        sub_4042f1(8);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(16, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x1d54c;
        sub_40425d(17, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(18, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x207ec;
        sub_40425d(19, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(20, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x23a8c;
        sub_40425d(21, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(22, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x26d2c;
        sub_40425d(23, 20, 380);
        sub_4040c4(p, a);
        p += 12000;
        sub_4041f5(158, 370, 390, 1);
        sub_4040c4(p, a);
        cd_stop(g_459ebc);
        break;
    case 1:
        sub_4041f5(151, 200, 160, 0);
        sub_4041f5(155, 340, 360, 0);
        p = 4700;
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(30, 20, 380, 1);
        sub_4040c4(p, a);
        p = 16650;
        sub_40425d(31, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(32, 20, 380, 1);
        sub_4040c4(p, a);
        p = 28600;
        sub_40425d(33, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(34, 20, 380, 1);
        sub_4040c4(p, a);
        p = 40550;
        sub_40425d(35, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(36, 20, 380, 1);
        sub_4040c4(p, a);
        p = 52000;
        sub_40425d(37, 20, 380);
        sub_4042f1(4);
        sub_4040c4(p, a);
        p += 2000;
        sub_4041f5(38, 20, 380, 1);
        sub_4040c4(p, a);
        p = 64450;
        sub_40425d(39, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(40, 20, 380, 1);
        sub_4040c4(p, a);
        p = 76400;
        sub_40425d(41, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(42, 20, 380, 1);
        sub_4040c4(p, a);
        p = 88350;
        sub_40425d(43, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(44, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x187cc;
        sub_40425d(45, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(46, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x1b67a;
        sub_40425d(47, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(48, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x1e334;
        sub_40425d(49, 20, 380);
        sub_4042f1(7);
        sub_4040c4(p, a);
        p += 2000;
        sub_4041f5(50, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x213d6;
        sub_40425d(51, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(52, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x24284;
        sub_40425d(53, 20, 380);
        sub_4040c4(p, a);
        p += 6000;
        sub_4041f5(159, 370, 390, 1);
        sub_4040c4(p, a);
        cd_stop(g_459ebc);
        break;
    case 2:
        sub_4041f5(152, 260, 160, 0);
        sub_4041f5(156, 340, 360, 0);
        p = 15900;
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(90, 20, 380, 1);
        sub_4040c4(p, a);
        p = 24600;
        sub_40425d(91, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(92, 20, 380, 1);
        sub_4040c4(p, a);
        p = 32575;
        sub_40425d(93, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(94, 20, 380, 1);
        sub_4040c4(p, a);
        p = 41275;
        sub_40425d(95, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(96, 20, 380, 1);
        sub_4040c4(p, a);
        p = 50338;
        sub_40425d(97, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(98, 20, 380, 1);
        sub_4040c4(p, a);
        p = 58675;
        sub_40425d(99, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(100, 20, 380, 1);
        sub_4040c4(p, a);
        p = 68100;
        sub_40425d(101, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        p = 76800;
        sub_4041c9();
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(102, 20, 380, 1);
        sub_4040c4(p, a);
        p = 85500;
        sub_40425d(103, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(104, 20, 380, 1);
        sub_4040c4(p, a);
        p = 93475;
        sub_40425d(105, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(106, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x18f1f;
        sub_40425d(107, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(108, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x1b286;
        sub_40425d(109, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(110, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x1d317;
        sub_40425d(111, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(112, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x1f7e8;
        sub_40425d(113, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        p = 0x219e4;
        sub_4041c9();
        sub_4042f1(12);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(114, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x23be0;
        sub_40425d(115, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(116, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x25b07;
        sub_40425d(117, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(118, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x27d03;
        sub_40425d(119, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(120, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x2a06a;
        sub_40425d(121, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(122, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x2c0fb;
        sub_40425d(123, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(124, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x2e5cc;
        sub_40425d(125, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        p = 0x307c8;
        sub_4041c9();
        sub_4042f1(13);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(126, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x329c4;
        sub_40425d(127, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(128, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x348eb;
        sub_40425d(129, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(130, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x36ae7;
        sub_40425d(131, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(132, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x38e4e;
        sub_40425d(133, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(134, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x3aedf;
        sub_40425d(135, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(136, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x3d246;
        sub_40425d(137, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(138, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x3f2d7;
        sub_40425d(139, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(140, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x417a8;
        sub_40425d(141, 20, 380);
        sub_4040c4(p, a);
        p += 21000;
        sub_4041f5(160, 370, 390, 1);
        sub_4040c4(p, a);
        cd_stop(g_459ebc);
        break;
    case 3:
        sub_4041f5(153, 140, 160, 0);
        sub_4041f5(157, 340, 360, 0);
        p = 3200;
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(60, 20, 380, 1);
        sub_4040c4(p, a);
        p = 15911;
        sub_40425d(61, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(62, 20, 380, 1);
        sub_4040c4(p, a);
        p = 27502;
        sub_40425d(63, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(64, 20, 380, 1);
        sub_4040c4(p, a);
        p = 39466;
        sub_40425d(65, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(66, 20, 380, 1);
        sub_4040c4(p, a);
        p = 53921;
        sub_40425d(67, 20, 380);
        sub_4042f1(1);
        sub_4040c4(p, a);
        p += 2000;
        sub_4041f5(68, 20, 380, 1);
        sub_4040c4(p, a);
        p = 66385;
        sub_40425d(69, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(70, 20, 380, 1);
        sub_4040c4(p, a);
        p = 78349;
        sub_40425d(71, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(72, 20, 380, 1);
        sub_4040c4(p, a);
        p = 90313;
        sub_40425d(73, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(74, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x19ab5;
        sub_40425d(75, 20, 380);
        sub_4042f1(2);
        sub_4040c4(p, a);
        p += 2000;
        sub_4041f5(76, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x1cb65;
        sub_40425d(77, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(78, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x1f8ac;
        sub_40425d(79, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(80, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x22768;
        sub_40425d(81, 20, 380);
        sub_4040c4(p, a);
        p += 1500;
        sub_4041f5(82, 20, 380, 1);
        sub_4040c4(p, a);
        p = 0x26ef7;
        sub_40425d(83, 20, 380);
        sub_4040c4(p, a);
        p += 4500;
        sub_4041f5(161, 370, 390, 1);
        sub_4040c4(p, a);
        cd_stop(g_459ebc);
        break;
    }
    cd_stop(g_459ebc);
    sub_4098cc(5);
    sub_423bd0();
    sub_424c2c();
    sub_4070f9(0);
    sub_428721(0);
    sub_40586a(g_459ebc, 24);
    sub_41b648();
    sub_4205a0();
    sub_420a42(9);
    sub_4098cc(0);
    sub_40a770();
    sub_409820(5);
    g_45ab74 = 10;
}
