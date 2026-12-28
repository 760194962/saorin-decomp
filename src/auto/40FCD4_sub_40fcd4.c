#include <windows.h>

// SYMBOL 0x45AE70 g_45ae70
// SYMBOL 0x45AE71 g_45ae71
// SYMBOL 0x45AE72 g_45ae72
// SYMBOL 0x45AE73 g_45ae73
// SYMBOL 0x45BFD0 g_45bfd0
// SYMBOL 0x45BFD1 g_45bfd1
// SYMBOL 0x45BFD2 g_45bfd2
// SYMBOL 0x45BFD3 g_45bfd3
// SYMBOL 0x45C420 g_45c420
// SYMBOL 0x45C920 g_45c920

extern unsigned char g_45ae70[];
extern unsigned char g_45ae71[];
extern unsigned char g_45ae72[];
extern char g_45ae73[];
extern char g_45bfd0[];
extern char g_45bfd1[];
extern char g_45bfd2[];
extern char g_45bfd3[];
extern unsigned char g_45c420[];
extern int g_45c920;

// FUNCTION 0x40FCD4
int sub_40fcd4(int a1, int a2, int a3)
{
    int p;

    a2 &= 255;
    if (a3 & 8) {
        for (p = 0; p < 256; p++) {
            if (g_45c420[p]) {
                if (a3 & 1) {
                    g_45bfd0[p * 4] = g_45ae70[p * 4] - g_45ae70[p * 4] * a2 / 255;
                } else {
                    g_45bfd0[p * 4] = g_45ae70[p * 4];
                }
                if (a3 & 2) {
                    g_45bfd1[p * 4] = g_45ae71[p * 4] - g_45ae71[p * 4] * a2 / 255;
                } else {
                    g_45bfd1[p * 4] = g_45ae71[p * 4];
                }
                if (a3 & 4) {
                    g_45bfd2[p * 4] = g_45ae72[p * 4] - g_45ae72[p * 4] * a2 / 255;
                } else {
                    g_45bfd2[p * 4] = g_45ae72[p * 4];
                }
            } else {
                g_45bfd0[p * 4] = g_45ae70[p * 4];
                g_45bfd1[p * 4] = g_45ae71[p * 4];
                g_45bfd2[p * 4] = g_45ae72[p * 4];
            }
            g_45bfd3[p * 4] = g_45ae73[p * 4];
        }
    } else {
        for (p = 0; p < 256; p++) {
            if (g_45c420[p]) {
                if (a3 & 1) {
                    g_45bfd0[p * 4] = (255 - g_45ae70[p * 4]) * a2 / 255 + g_45ae70[p * 4];
                } else {
                    g_45bfd0[p * 4] = g_45ae70[p * 4];
                }
                if (a3 & 2) {
                    g_45bfd1[p * 4] = (255 - g_45ae71[p * 4]) * a2 / 255 + g_45ae71[p * 4];
                } else {
                    g_45bfd1[p * 4] = g_45ae71[p * 4];
                }
                if (a3 & 4) {
                    g_45bfd2[p * 4] = (255 - g_45ae72[p * 4]) * a2 / 255 + g_45ae72[p * 4];
                } else {
                    g_45bfd2[p * 4] = g_45ae72[p * 4];
                }
            } else {
                g_45bfd0[p * 4] = g_45ae70[p * 4];
                g_45bfd1[p * 4] = g_45ae71[p * 4];
                g_45bfd2[p * 4] = g_45ae72[p * 4];
            }
            g_45bfd3[p * 4] = g_45ae73[p * 4];
        }
    }
    AnimatePalette(g_45c920, 0, 256, (int)g_45bfd0);
}
