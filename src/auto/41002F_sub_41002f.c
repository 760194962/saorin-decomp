#include <windows.h>

// SYMBOL 0x45A2D0 g_45a2d0
// SYMBOL 0x45A2D1 g_45a2d1
// SYMBOL 0x45A2D2 g_45a2d2
// SYMBOL 0x45A2D3 g_45a2d3
// SYMBOL 0x45BFD0 g_45bfd0
// SYMBOL 0x45BFD1 g_45bfd1
// SYMBOL 0x45BFD2 g_45bfd2
// SYMBOL 0x45BFD3 g_45bfd3
// SYMBOL 0x45C420 g_45c420
// SYMBOL 0x45C920 g_45c920

extern unsigned char g_45a2d0[];
extern unsigned char g_45a2d1[];
extern unsigned char g_45a2d2[];
extern char g_45a2d3[];
extern char g_45bfd0[];
extern char g_45bfd1[];
extern char g_45bfd2[];
extern char g_45bfd3[];
extern unsigned char g_45c420[];
extern int g_45c920;

// FUNCTION 0x41002F
int sub_41002f(int a1, int a2, int a3)
{
    int p;

    a2 &= 255;
    if (a3 & 8) {
        for (p = 0; p < 256; p++) {
            if (g_45c420[p]) {
                if (a3 & 1) {
                    g_45bfd0[p * 4] = g_45a2d0[p * 4] - g_45a2d0[p * 4] * a2 / 255;
                } else {
                    g_45bfd0[p * 4] = g_45a2d0[p * 4];
                }
                if (a3 & 2) {
                    g_45bfd1[p * 4] = g_45a2d1[p * 4] - g_45a2d1[p * 4] * a2 / 255;
                } else {
                    g_45bfd1[p * 4] = g_45a2d1[p * 4];
                }
                if (a3 & 4) {
                    g_45bfd2[p * 4] = g_45a2d2[p * 4] - g_45a2d2[p * 4] * a2 / 255;
                } else {
                    g_45bfd2[p * 4] = g_45a2d2[p * 4];
                }
            } else {
                g_45bfd0[p * 4] = g_45a2d0[p * 4];
                g_45bfd1[p * 4] = g_45a2d1[p * 4];
                g_45bfd2[p * 4] = g_45a2d2[p * 4];
            }
            g_45bfd3[p * 4] = g_45a2d3[p * 4];
        }
    } else {
        for (p = 0; p < 256; p++) {
            if (g_45c420[p]) {
                if (a3 & 1) {
                    g_45bfd0[p * 4] = (255 - g_45a2d0[p * 4]) * a2 / 255 + g_45a2d0[p * 4];
                } else {
                    g_45bfd0[p * 4] = g_45a2d0[p * 4];
                }
                if (a3 & 2) {
                    g_45bfd1[p * 4] = (255 - g_45a2d1[p * 4]) * a2 / 255 + g_45a2d1[p * 4];
                } else {
                    g_45bfd1[p * 4] = g_45a2d1[p * 4];
                }
                if (a3 & 4) {
                    g_45bfd2[p * 4] = (255 - g_45a2d2[p * 4]) * a2 / 255 + g_45a2d2[p * 4];
                } else {
                    g_45bfd2[p * 4] = g_45a2d2[p * 4];
                }
            } else {
                g_45bfd0[p * 4] = g_45a2d0[p * 4];
                g_45bfd1[p * 4] = g_45a2d1[p * 4];
                g_45bfd2[p * 4] = g_45a2d2[p * 4];
            }
            g_45bfd3[p * 4] = g_45a2d3[p * 4];
        }
    }
    AnimatePalette(g_45c920, 0, 256, (int)g_45bfd0);
}
