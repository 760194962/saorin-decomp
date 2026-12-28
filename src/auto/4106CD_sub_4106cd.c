#include <windows.h>

// SYMBOL 0x45A2D0 g_45a2d0
// SYMBOL 0x45A2D1 g_45a2d1
// SYMBOL 0x45A2D2 g_45a2d2
// SYMBOL 0x45A2D3 g_45a2d3
// SYMBOL 0x45AE70 g_45ae70
// SYMBOL 0x45AE71 g_45ae71
// SYMBOL 0x45AE72 g_45ae72
// SYMBOL 0x45AE73 g_45ae73
// SYMBOL 0x45C420 g_45c420

extern unsigned char g_45a2d0[];
extern unsigned char g_45a2d1[];
extern unsigned char g_45a2d2[];
extern char g_45a2d3[];
extern unsigned char g_45ae70[];
extern unsigned char g_45ae71[];
extern unsigned char g_45ae72[];
extern char g_45ae73[];
extern unsigned char g_45c420[];

// FUNCTION 0x4106CD
int sub_4106cd(int a1, int a2, int a3)
{
    int p;

    a2 &= 255;
    if (a3 & 8) {
        for (p = 0; p < 256; p++) {
            if (g_45c420[p]) {
                if (a3 & 1) {
                    g_45a2d0[p * 4] = g_45a2d0[p * 4] - g_45ae70[p * 4] * a2 / 255;
                    goto L_410757;
                }
L_410757: ;
                if (a3 & 2) {
                    g_45a2d1[p * 4] = g_45a2d1[p * 4] - g_45ae71[p * 4] * a2 / 255;
                    goto L_410798;
                }
L_410798: ;
                if (a3 & 4) {
                    g_45a2d2[p * 4] = g_45a2d2[p * 4] - g_45ae72[p * 4] * a2 / 255;
                    goto L_4107d9;
                }
L_4107d9: ;
                g_45a2d3[p * 4] = g_45ae73[p * 4];
            }
        }
        return;
    }
    for (p = 0; p < 256; p++) {
        if (g_45c420[p]) {
            if (a3 & 1) {
                g_45a2d0[p * 4] = (255 - g_45ae70[p * 4]) * a2 / 255 + g_45a2d0[p * 4];
                goto L_41086c;
            }
L_41086c: ;
            if (a3 & 2) {
                g_45a2d1[p * 4] = (255 - g_45ae71[p * 4]) * a2 / 255 + g_45a2d1[p * 4];
                goto L_4108b2;
            }
L_4108b2: ;
            if (a3 & 4) {
                g_45a2d2[p * 4] = (255 - g_45ae72[p * 4]) * a2 / 255 + g_45a2d2[p * 4];
                goto L_4108f8;
            }
L_4108f8: ;
            g_45a2d3[p * 4] = g_45ae73[p * 4];
        }
    }
}
