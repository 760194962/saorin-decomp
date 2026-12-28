#include <windows.h>

// SYMBOL 0x40586A sub_40586a
// SYMBOL 0x4059B6 cd_stop
// SYMBOL 0x407046 sub_407046
// SYMBOL 0x4070F9 sub_4070f9
// SYMBOL 0x4072E4 sub_4072e4
// SYMBOL 0x4098CC sub_4098cc
// SYMBOL 0x40997B sub_40997b
// SYMBOL 0x409A27 sub_409a27
// SYMBOL 0x409F95 sub_409f95
// SYMBOL 0x40F9BD sub_40f9bd
// SYMBOL 0x410C37 sub_410c37
// SYMBOL 0x4174C0 sub_4174c0
// SYMBOL 0x418DAB sub_418dab
// SYMBOL 0x418E56 sub_418e56
// SYMBOL 0x418F13 sub_418f13
// SYMBOL 0x423BD0 sub_423bd0
// SYMBOL 0x423C3E sub_423c3e
// SYMBOL 0x424C2C sub_424c2c
// SYMBOL 0x459EBC g_459ebc
// SYMBOL 0x45A208 g_45a208
// SYMBOL 0x45C930 g_45c930
// SYMBOL 0x45C934 g_45c934
// SYMBOL 0x45C938 g_45c938
// SYMBOL 0x45C93C g_45c93c
// SYMBOL 0x45C944 g_45c944

int sub_40586a();
int cd_stop();
int sub_407046();
int sub_4070f9();
int sub_4072e4();
int sub_4098cc();
int sub_40997b();
int sub_409a27();
int sub_409f95();
int sub_40f9bd();
int sub_410c37();
int sub_4174c0();
int sub_418dab();
int sub_418e56();
int sub_418f13();
int sub_423bd0();
int sub_423c3e();
int sub_424c2c();
extern int g_459ebc;
extern char g_45a208;
extern int g_45c930;
extern int g_45c934;
extern int g_45c938;
extern int g_45c93c;
extern int g_45c944;

// FUNCTION 0x418890
int sub_418890(void)
{
    int p;
    int a;
    int b;
    int c;
    char d[8];
    int e[14];
    int f;
    int g;
    int h;
    char i[64];

    g = 0;
    sub_4098cc(5);
    sub_423bd0();
    sub_424c2c();
    sub_407046("rogo.pak", "leafrogo.grp", 0);
    g_45c934 = 1;
    g_45c930 = 0;
    if (g_45c944) {
        f = g_45c944;
        p = *(unsigned short *)f;
        a = *(unsigned short *)(f + 2);
    }
    if (p > 640) {
        g_45c938 = -(p - 640 >> 1);
    } else {
        g_45c938 = 640 - p >> 1;
    }
    if (a > 480) {
        g_45c93c = 0;
    } else {
        g_45c93c = 480 - a >> 1;
    }
    for (b = 0; b < 16; b++) {
        sub_410c37((int)e + b * 4, b + 16);
    }
    sub_418f13((int)&g);
    if (!g) {
        sub_4098cc(0);
    }
    sub_418f13((int)&g);
    if (!g) {
        for (b = 0; b < 16; b++) {
            i[b * 4] = 0;
            i[b * 4 + 1] = 0;
            i[b * 4 + 2] = 0;
            i[b * 4 + 3] = 1;
            sub_40f9bd(b + 16, (int)i + b * 4);
        }
        sub_409f95();
    }
    if (!g) {
        g_45a208 = 16;
        sub_423bd0();
        g_45a208 = 0;
        sub_424c2c();
    }
    if (!g) {
        sub_40586a(g_459ebc, 2);
    }
    sub_418f13((int)&g);
    if (!g) {
        sub_409a27(15);
        sub_418e56((int)&g, 100);
    }
    sub_418f13((int)&g);
    if (!g) {
        for (b = 0; b < 16; b++) {
            i[b * 4] = -1;
            i[b * 4 + 1] = -1;
            i[b * 4 + 2] = -1;
            i[b * 4 + 3] = 1;
            sub_40f9bd(b + 16, (int)i + b * 4);
        }
    }
    if (!g) {
        for (b = 1; b <= 4; b++) {
            sub_40f9bd(b + 16, (int)e + b * 4);
        }
    }
    if (!g) {
        sub_409f95();
    }
    if (!g) {
        sub_409a27(0);
    }
    if (!g) {
        sub_4072e4();
        sub_423c3e();
        sub_424c2c();
    }
    if (!g) {
        sub_40997b(8);
    }
    sub_418f13((int)&g);
    if (!g) {
        for (b = 0; b < 80; b++) {
            if (b == 50) {
                d[0] = -48;
                d[1] = -48;
                d[2] = -48;
            }
            for (c = 5; c < 16; c++) {
                h = c + b - 20;
                if (h & 1) {
                    sub_418dab((int)e + c * 4, h / 2);
                    sub_40f9bd(c + 16, (int)e + c * 4);
                }
            }
            sub_409f95();
            sub_418e56((int)&g, 40);
            if (g) {
                break;
            }
        }
    }
    if (!g) {
        for (b = 0; b < 160; b += 5) {
            sub_418f13((int)&g);
            if (g) {
                break;
            }
            if (b & 1) {
                sub_423c3e();
            }
            for (c = 0; c < 5; c++) {
                h = b - c * 4;
                if (h >= 0) {
                    sub_4174c0(0, h, 639, h, 0);
                    sub_4174c0(0, 479 - h, 639, 479 - h, 0);
                }
            }
            if (b & 1) {
                sub_423c3e();
                sub_424c2c();
            }
        }
    }
    if (!g) {
        sub_418e56((int)&g, 1000);
    }
    sub_4098cc(5);
    sub_423bd0();
    sub_424c2c();
    sub_4070f9(0);
    cd_stop(g_459ebc);
}
