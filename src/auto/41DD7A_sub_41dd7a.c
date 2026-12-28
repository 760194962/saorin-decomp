#include <windows.h>

// SYMBOL 0x407046 sub_407046
// SYMBOL 0x4072E4 sub_4072e4
// SYMBOL 0x409820 sub_409820
// SYMBOL 0x4098CC sub_4098cc
// SYMBOL 0x423BD0 sub_423bd0
// SYMBOL 0x423C3E sub_423c3e
// SYMBOL 0x424C2C sub_424c2c
// SYMBOL 0x426448 sub_426448
// SYMBOL 0x4265B4 sub_4265b4
// SYMBOL 0x456510 g_456510
// SYMBOL 0x456514 g_456514
// SYMBOL 0x456518 g_456518
// SYMBOL 0x45651C g_45651c
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45C930 g_45c930
// SYMBOL 0x45C934 g_45c934
// SYMBOL 0x45C938 g_45c938
// SYMBOL 0x45C93C g_45c93c
// SYMBOL 0x45C944 g_45c944

int sub_407046();
int sub_4072e4();
int sub_409820();
int sub_4098cc();
int sub_423bd0();
int sub_423c3e();
int sub_424c2c();
int sub_426448();
int sub_4265b4();
extern int g_456510;
extern int g_456514;
extern int g_456518;
extern int g_45651c;
extern int g_45ab74;
extern int g_45c930[];
extern int g_45c934[];
extern int g_45c938[];
extern int g_45c93c[];
extern int g_45c944[];

// FUNCTION 0x41DD7A
int sub_41dd7a(int a1, int a2, int a3)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    unsigned char g;

    sub_407046(a1, a2, a3);
    sub_4098cc(0);
    g_45c934[a3 * 9] = 1;
    g_45c930[a3 * 9] = 1;
    if (g_45c944[a3 * 9]) {
        e = g_45c944[a3 * 9];
        a = *(unsigned short *)e;
        b = *(unsigned short *)(e + 2);
    }
    if (a > 640) {
        g_45c938[a3 * 9] = -(a - 640 >> 1);
        g_45651c = 0;
        g_456510 = -(a - 640);
    } else {
        g_45c938[a3 * 9] = 640 - a >> 1;
        g_45651c = 640 - a >> 1;
        g_456510 = 640 - a >> 1;
    }
    if (b > 480) {
        g_45c93c[a3 * 9] = 0;
        g_456514 = 0;
        g_456518 = -(b - 480);
    } else {
        g_45c93c[a3 * 9] = 480 - b >> 1;
        g_456514 = 480 - b >> 1;
        g_456518 = 480 - b >> 1;
    }
    sub_4072e4();
    sub_423c3e();
    sub_424c2c();
    sub_409820(5);
    if (b > 480) {
        p = 0;
        sub_4265b4(0);
        while (1) {
            if (g_45ab74 == 9) {
                return;
            }
            sub_426448((int)&f, (int)&d, (int)&g);
            if (g & 32) {
                return;
            }
            if (g & 16) {
                g_45ab74 = 9;
                return;
            }
            for (c = 0; c < 16; c++) {
                if (g_45c93c[a3 * 9] > g_456518) {
                    g_45c93c[a3 * 9]--;
                } else {
                    p = 1;
                }
            }
            sub_423bd0();
            sub_4072e4();
            sub_423c3e();
            sub_424c2c();
            if (p == 1) {
                return;
            }
        }
    }
}
