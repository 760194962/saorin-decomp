#include <windows.h>

// SYMBOL 0x40F8EF sub_40f8ef
// SYMBOL 0x43CF58 g_43cf58
// SYMBOL 0x43CF59 g_43cf59
// SYMBOL 0x43CF5A g_43cf5a
// SYMBOL 0x43CF73 g_43cf73
// SYMBOL 0x43CF74 g_43cf74
// SYMBOL 0x43CF75 g_43cf75
// SYMBOL 0x45A2D0 g_45a2d0
// SYMBOL 0x45A2D1 g_45a2d1
// SYMBOL 0x45A2D2 g_45a2d2
// SYMBOL 0x45A2D3 g_45a2d3
// SYMBOL 0x45A6A4 g_45a6a4
// SYMBOL 0x45A6A5 g_45a6a5
// SYMBOL 0x45A6A6 g_45a6a6
// SYMBOL 0x45AE70 g_45ae70
// SYMBOL 0x45AE71 g_45ae71
// SYMBOL 0x45AE72 g_45ae72
// SYMBOL 0x45AE73 g_45ae73
// SYMBOL 0x45B244 g_45b244
// SYMBOL 0x45B245 g_45b245
// SYMBOL 0x45B246 g_45b246
// SYMBOL 0x45BD80 g_45bd80
// SYMBOL 0x45C3D0 g_45c3d0
// SYMBOL 0x45C920 g_45c920

int sub_40f8ef();
extern char g_43cf58[];
extern char g_43cf59[];
extern char g_43cf5a[];
extern char g_43cf73[];
extern char g_43cf74[];
extern char g_43cf75[];
extern char g_45a2d0[];
extern char g_45a2d1[];
extern char g_45a2d2[];
extern char g_45a2d3[];
extern char g_45a6a4[];
extern char g_45a6a5[];
extern char g_45a6a6[];
extern char g_45ae70[];
extern char g_45ae71[];
extern char g_45ae72[];
extern char g_45ae73[];
extern char g_45b244[];
extern char g_45b245[];
extern char g_45b246[];
extern int g_45bd80[];
extern int g_45c3d0[];
extern int g_45c920;

// FUNCTION 0x40F570
int sub_40f570(int a1)
{
    int p;
    int a;
    int b;

    a = GlobalAlloc(8258, 1043);
    b = GlobalLock(a);
    *(short *)b = 768;
    *(short *)(b + 2) = 256;
    for (p = 0; p < 256; p++) {
        *(char *)(b + p * 4 + 4) = *(char *)&p;
        g_45a2d0[p * 4] = *(char *)(b + p * 4 + 4);
        g_45ae70[p * 4] = g_45a2d0[p * 4];
        *(char *)(b + p * 4 + 5) = *(char *)&p;
        g_45a2d1[p * 4] = *(char *)(b + p * 4 + 5);
        g_45ae71[p * 4] = g_45a2d1[p * 4];
        *(char *)(b + p * 4 + 6) = *(char *)&p;
        g_45a2d2[p * 4] = *(char *)(b + p * 4 + 6);
        g_45ae72[p * 4] = g_45a2d2[p * 4];
        *(char *)(b + p * 4 + 7) = 1;
        g_45a2d3[p * 4] = *(char *)(b + p * 4 + 7);
        g_45ae73[p * 4] = g_45a2d3[p * 4];
    }
    for (p = 0; p < 9; p++) {
        *(char *)(b + p * 4 + 4) = g_43cf58[p * 3];
        g_45a2d0[p * 4] = *(char *)(b + p * 4 + 4);
        g_45ae70[p * 4] = g_45a2d0[p * 4];
        *(char *)(b + p * 4 + 5) = g_43cf59[p * 3];
        g_45a2d1[p * 4] = *(char *)(b + p * 4 + 5);
        g_45ae71[p * 4] = g_45a2d1[p * 4];
        *(char *)(b + p * 4 + 6) = g_43cf5a[p * 3];
        g_45a2d2[p * 4] = *(char *)(b + p * 4 + 6);
        g_45ae72[p * 4] = g_45a2d2[p * 4];
    }
    for (p = 0; p < 9; p++) {
        *(char *)(b + p * 4 + 984) = g_43cf73[p * 3];
        g_45a6a4[p * 4] = *(char *)(b + p * 4 + 984);
        g_45b244[p * 4] = g_45a6a4[p * 4];
        *(char *)(b + p * 4 + 985) = g_43cf74[p * 3];
        g_45a6a5[p * 4] = *(char *)(b + p * 4 + 985);
        g_45b245[p * 4] = g_45a6a5[p * 4];
        *(char *)(b + p * 4 + 986) = g_43cf75[p * 3];
        g_45a6a6[p * 4] = *(char *)(b + p * 4 + 986);
        g_45b246[p * 4] = g_45a6a6[p * 4];
    }
    g_45c920 = CreatePalette(b);
    GlobalUnlock(a);
    GlobalFree(a);
    for (p = 0; p < 20; p++) {
        g_45bd80[p] = p;
        g_45c3d0[p] = GetSysColor(p);
    }
    sub_40f8ef(a1);
}
