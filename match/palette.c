#include <windows.h>

int file_load_ask();
int mem_copy();
int pak_load();
int pal_apply();
int pal_flush(void);
int pal_realize(int a1);

extern char g_sys_pal_low[];
extern char g_sys_pal_low_g[];
extern char g_sys_pal_low_b[];
extern char g_sys_pal_high[];
extern char g_sys_pal_high_g[];
extern char g_sys_pal_high_b[];
extern unsigned char g_pal[];
extern unsigned char g_pal_g[];
extern unsigned char g_pal_b[];
extern char g_pal_flags[];
extern char g_pal_245[];
extern char g_pal_245_g[];
extern char g_pal_245_b[];
extern unsigned char g_pal_org[];
extern unsigned char g_pal_org_g[];
extern unsigned char g_pal_org_b[];
extern char g_pal_org_flags[];
extern char g_pal_org_245[];
extern char g_pal_org_245_g[];
extern char g_pal_org_245_b[];
extern int g_sys_color_no[];
extern int g_sys_color[];
extern int g_hpal;
extern unsigned char g_pal_mask[];
extern char g_pal_mask_1[];
extern char g_pal_fade[];
extern char g_pal_fade_g[];
extern char g_pal_fade_b[];
extern char g_pal_fade_flags[];
extern int g_pal_saved;

// FUNCTION 0x40F570
int pal_init(int a1)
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
        g_pal[p * 4] = *(char *)(b + p * 4 + 4);
        g_pal_org[p * 4] = g_pal[p * 4];
        *(char *)(b + p * 4 + 5) = *(char *)&p;
        g_pal_g[p * 4] = *(char *)(b + p * 4 + 5);
        g_pal_org_g[p * 4] = g_pal_g[p * 4];
        *(char *)(b + p * 4 + 6) = *(char *)&p;
        g_pal_b[p * 4] = *(char *)(b + p * 4 + 6);
        g_pal_org_b[p * 4] = g_pal_b[p * 4];
        *(char *)(b + p * 4 + 7) = 1;
        g_pal_flags[p * 4] = *(char *)(b + p * 4 + 7);
        g_pal_org_flags[p * 4] = g_pal_flags[p * 4];
    }
    for (p = 0; p < 9; p++) {
        *(char *)(b + p * 4 + 4) = g_sys_pal_low[p * 3];
        g_pal[p * 4] = *(char *)(b + p * 4 + 4);
        g_pal_org[p * 4] = g_pal[p * 4];
        *(char *)(b + p * 4 + 5) = g_sys_pal_low_g[p * 3];
        g_pal_g[p * 4] = *(char *)(b + p * 4 + 5);
        g_pal_org_g[p * 4] = g_pal_g[p * 4];
        *(char *)(b + p * 4 + 6) = g_sys_pal_low_b[p * 3];
        g_pal_b[p * 4] = *(char *)(b + p * 4 + 6);
        g_pal_org_b[p * 4] = g_pal_b[p * 4];
    }
    for (p = 0; p < 9; p++) {
        *(char *)(b + p * 4 + 984) = g_sys_pal_high[p * 3];
        g_pal_245[p * 4] = *(char *)(b + p * 4 + 984);
        g_pal_org_245[p * 4] = g_pal_245[p * 4];
        *(char *)(b + p * 4 + 985) = g_sys_pal_high_g[p * 3];
        g_pal_245_g[p * 4] = *(char *)(b + p * 4 + 985);
        g_pal_org_245_g[p * 4] = g_pal_245_g[p * 4];
        *(char *)(b + p * 4 + 986) = g_sys_pal_high_b[p * 3];
        g_pal_245_b[p * 4] = *(char *)(b + p * 4 + 986);
        g_pal_org_245_b[p * 4] = g_pal_245_b[p * 4];
    }
    g_hpal = CreatePalette(b);
    GlobalUnlock(a);
    GlobalFree(a);
    for (p = 0; p < 20; p++) {
        g_sys_color_no[p] = p;
        g_sys_color[p] = GetSysColor(p);
    }
    pal_realize(a1);
}

// FUNCTION 0x40F8C6
int pal_exit(void)
{
    SetSysColors(20, (int)g_sys_color_no, (int)g_sys_color);
    DeleteObject(g_hpal);
}

// FUNCTION 0x40F8EF
int pal_realize(int a1)
{
    SelectPalette(a1, g_hpal, 0);
    RealizePalette(a1);
}

// FUNCTION 0x40F916
int pal_reset(void)
{
    int p;

    for (p = 0; p < 256; p++) {
        g_pal[p * 4] = g_pal_org[p * 4];
        g_pal_g[p * 4] = g_pal_org_g[p * 4];
        g_pal_b[p * 4] = g_pal_org_b[p * 4];
        g_pal_flags[p * 4] = g_pal_org_flags[p * 4];
    }
    pal_flush();
}

// FUNCTION 0x40F99A
int pal_flush(void)
{
    SetPaletteEntries(g_hpal, 0, 256, (int)g_pal);
}

// FUNCTION 0x40F9BD
int pal_set(int a1, int a2)
{
    if ((a1 &= 255) && a1 != 255) {
        a1--;
        SetPaletteEntries(g_hpal, a1, 1, a2);
        g_pal[a1 * 4] = *(char *)a2;
        g_pal_org[a1 * 4] = g_pal[a1 * 4];
        g_pal_g[a1 * 4] = *(char *)(a2 + 1);
        g_pal_org_g[a1 * 4] = g_pal_g[a1 * 4];
        g_pal_b[a1 * 4] = *(char *)(a2 + 2);
        g_pal_org_b[a1 * 4] = g_pal_b[a1 * 4];
        g_pal_flags[a1 * 4] = *(char *)(a2 + 3);
        g_pal_org_flags[a1 * 4] = g_pal_flags[a1 * 4];
    }
}

// FUNCTION 0x40FA8A
int pal_load_file(int a1)
{
    char p;
    int a;
    int b;
    int c;
    int d;
    int e;

    if (file_load_ask(a1, (int)&a)) {
        b = GlobalLock(a);
        c = *(unsigned short *)b;
        b += 2;
        for (e = 0; e < c; e++) {
            d = *(unsigned char *)b;
            b++;
            p = *(char *)b;
            b++;
            *((char *)&p + 1) = *(char *)b;
            b++;
            *((char *)&p + 2) = *(char *)b;
            b++;
            *((char *)&p + 3) = 1;
            pal_set(d, (int)&p);
        }
        GlobalUnlock(a);
        GlobalFree(a);
    }
}

// FUNCTION 0x40FB42
int pal_load(int a1, int a2)
{
    char p;
    int a;
    int b;
    int d;
    int e;
    int c;

    if (pak_load(a1, a2, 1, (int)&a)) {
        b = GlobalLock(a);
        c = *(unsigned short *)b;
        b += 2;
        for (e = 0; c > e; e++) {
            d = *(unsigned char *)b;
            b++;
            p = *(char *)b;
            b++;
            *((char *)&p + 1) = *(char *)b;
            b++;
            *((char *)&p + 2) = *(char *)b;
            b++;
            *((char *)&p + 3) = 1;
            pal_set(d, (int)&p);
        }
        GlobalUnlock(a);
        GlobalFree(a);
    }
}

// FUNCTION 0x40FC00
int pal_mask_all(unsigned char a1)
{
    int p;

    if (!a1) {
        for (p = 0; p < 256; p++) {
            g_pal_mask[p] = 0;
        }
        return;
    }
    for (p = 0; p < 256; p++) {
        g_pal_mask[p] = 1;
    }
}

// FUNCTION 0x40FC76
int pal_mask_on(int a1)
{
    if ((a1 &= 255) && a1 != 255) {
        g_pal_mask_1[a1] = 1;
    }
}

// FUNCTION 0x40FCA5
int pal_mask_off(int a1)
{
    if ((a1 &= 255) && a1 != 255) {
        g_pal_mask_1[a1] = 0;
    }
}

// FUNCTION 0x40FCD4
int pal_fade_original(int a1, int a2, int a3)
{
    int p;

    a2 &= 255;
    if (a3 & 8) {
        for (p = 0; p < 256; p++) {
            if (g_pal_mask[p]) {
                if (a3 & 1) {
                    g_pal_fade[p * 4] = g_pal_org[p * 4] - g_pal_org[p * 4] * a2 / 255;
                } else {
                    g_pal_fade[p * 4] = g_pal_org[p * 4];
                }
                if (a3 & 2) {
                    g_pal_fade_g[p * 4] = g_pal_org_g[p * 4] - g_pal_org_g[p * 4] * a2 / 255;
                } else {
                    g_pal_fade_g[p * 4] = g_pal_org_g[p * 4];
                }
                if (a3 & 4) {
                    g_pal_fade_b[p * 4] = g_pal_org_b[p * 4] - g_pal_org_b[p * 4] * a2 / 255;
                } else {
                    g_pal_fade_b[p * 4] = g_pal_org_b[p * 4];
                }
            } else {
                g_pal_fade[p * 4] = g_pal_org[p * 4];
                g_pal_fade_g[p * 4] = g_pal_org_g[p * 4];
                g_pal_fade_b[p * 4] = g_pal_org_b[p * 4];
            }
            g_pal_fade_flags[p * 4] = g_pal_org_flags[p * 4];
        }
    } else {
        for (p = 0; p < 256; p++) {
            if (g_pal_mask[p]) {
                if (a3 & 1) {
                    g_pal_fade[p * 4] = (255 - g_pal_org[p * 4]) * a2 / 255 + g_pal_org[p * 4];
                } else {
                    g_pal_fade[p * 4] = g_pal_org[p * 4];
                }
                if (a3 & 2) {
                    g_pal_fade_g[p * 4] = (255 - g_pal_org_g[p * 4]) * a2 / 255 + g_pal_org_g[p * 4];
                } else {
                    g_pal_fade_g[p * 4] = g_pal_org_g[p * 4];
                }
                if (a3 & 4) {
                    g_pal_fade_b[p * 4] = (255 - g_pal_org_b[p * 4]) * a2 / 255 + g_pal_org_b[p * 4];
                } else {
                    g_pal_fade_b[p * 4] = g_pal_org_b[p * 4];
                }
            } else {
                g_pal_fade[p * 4] = g_pal_org[p * 4];
                g_pal_fade_g[p * 4] = g_pal_org_g[p * 4];
                g_pal_fade_b[p * 4] = g_pal_org_b[p * 4];
            }
            g_pal_fade_flags[p * 4] = g_pal_org_flags[p * 4];
        }
    }
    AnimatePalette(g_hpal, 0, 256, (int)g_pal_fade);
}

// FUNCTION 0x41002F
int pal_fade(int a1, int a2, int a3)
{
    int p;

    a2 &= 255;
    if (a3 & 8) {
        for (p = 0; p < 256; p++) {
            if (g_pal_mask[p]) {
                if (a3 & 1) {
                    g_pal_fade[p * 4] = g_pal[p * 4] - g_pal[p * 4] * a2 / 255;
                } else {
                    g_pal_fade[p * 4] = g_pal[p * 4];
                }
                if (a3 & 2) {
                    g_pal_fade_g[p * 4] = g_pal_g[p * 4] - g_pal_g[p * 4] * a2 / 255;
                } else {
                    g_pal_fade_g[p * 4] = g_pal_g[p * 4];
                }
                if (a3 & 4) {
                    g_pal_fade_b[p * 4] = g_pal_b[p * 4] - g_pal_b[p * 4] * a2 / 255;
                } else {
                    g_pal_fade_b[p * 4] = g_pal_b[p * 4];
                }
            } else {
                g_pal_fade[p * 4] = g_pal[p * 4];
                g_pal_fade_g[p * 4] = g_pal_g[p * 4];
                g_pal_fade_b[p * 4] = g_pal_b[p * 4];
            }
            g_pal_fade_flags[p * 4] = g_pal_flags[p * 4];
        }
    } else {
        for (p = 0; p < 256; p++) {
            if (g_pal_mask[p]) {
                if (a3 & 1) {
                    g_pal_fade[p * 4] = (255 - g_pal[p * 4]) * a2 / 255 + g_pal[p * 4];
                } else {
                    g_pal_fade[p * 4] = g_pal[p * 4];
                }
                if (a3 & 2) {
                    g_pal_fade_g[p * 4] = (255 - g_pal_g[p * 4]) * a2 / 255 + g_pal_g[p * 4];
                } else {
                    g_pal_fade_g[p * 4] = g_pal_g[p * 4];
                }
                if (a3 & 4) {
                    g_pal_fade_b[p * 4] = (255 - g_pal_b[p * 4]) * a2 / 255 + g_pal_b[p * 4];
                } else {
                    g_pal_fade_b[p * 4] = g_pal_b[p * 4];
                }
            } else {
                g_pal_fade[p * 4] = g_pal[p * 4];
                g_pal_fade_g[p * 4] = g_pal_g[p * 4];
                g_pal_fade_b[p * 4] = g_pal_b[p * 4];
            }
            g_pal_fade_flags[p * 4] = g_pal_flags[p * 4];
        }
    }
    AnimatePalette(g_hpal, 0, 256, (int)g_pal_fade);
}

// FUNCTION 0x41038A
int pal_tint(int a1, int a2, int a3)
{
    int p;

    a2 &= 255;
    if (a3 & 8) {
        for (p = 0; p < 256; p++) {
            if (g_pal_mask[p]) {
                if (a3 & 1) {
                    g_pal[p * 4] = g_pal_org[p * 4] - g_pal_org[p * 4] * a2 / 255;
                } else {
                    g_pal[p * 4] = g_pal_org[p * 4];
                }
                if (a3 & 2) {
                    g_pal_g[p * 4] = g_pal_org_g[p * 4] - g_pal_org_g[p * 4] * a2 / 255;
                } else {
                    g_pal_g[p * 4] = g_pal_org_g[p * 4];
                }
                if (a3 & 4) {
                    g_pal_b[p * 4] = g_pal_org_b[p * 4] - g_pal_org_b[p * 4] * a2 / 255;
                } else {
                    g_pal_b[p * 4] = g_pal_org_b[p * 4];
                }
            } else {
                g_pal[p * 4] = g_pal_org[p * 4];
                g_pal_g[p * 4] = g_pal_org_g[p * 4];
                g_pal_b[p * 4] = g_pal_org_b[p * 4];
            }
            g_pal_flags[p * 4] = g_pal_org_flags[p * 4];
        }
        return;
    }
    for (p = 0; p < 256; p++) {
        if (g_pal_mask[p]) {
            if (a3 & 1) {
                g_pal[p * 4] = (255 - g_pal_org[p * 4]) * a2 / 255 + g_pal_org[p * 4];
            } else {
                g_pal[p * 4] = g_pal_org[p * 4];
            }
            if (a3 & 2) {
                g_pal_g[p * 4] = (255 - g_pal_org_g[p * 4]) * a2 / 255 + g_pal_org_g[p * 4];
            } else {
                g_pal_g[p * 4] = g_pal_org_g[p * 4];
            }
            if (a3 & 4) {
                g_pal_b[p * 4] = (255 - g_pal_org_b[p * 4]) * a2 / 255 + g_pal_org_b[p * 4];
            } else {
                g_pal_b[p * 4] = g_pal_org_b[p * 4];
            }
        } else {
            g_pal[p * 4] = g_pal_org[p * 4];
            g_pal_g[p * 4] = g_pal_org_g[p * 4];
            g_pal_b[p * 4] = g_pal_org_b[p * 4];
        }
        g_pal_flags[p * 4] = g_pal_org_flags[p * 4];
    }
}

// FUNCTION 0x4106CD
int pal_tint_add(int a1, int a2, int a3)
{
    int p;

    a2 &= 255;
    if (a3 & 8) {
        for (p = 0; p < 256; p++) {
            if (g_pal_mask[p]) {
                if (a3 & 1) {
                    g_pal[p * 4] = g_pal[p * 4] - g_pal_org[p * 4] * a2 / 255;
                    goto L_410757;
                }
L_410757: ;
                if (a3 & 2) {
                    g_pal_g[p * 4] = g_pal_g[p * 4] - g_pal_org_g[p * 4] * a2 / 255;
                    goto L_410798;
                }
L_410798: ;
                if (a3 & 4) {
                    g_pal_b[p * 4] = g_pal_b[p * 4] - g_pal_org_b[p * 4] * a2 / 255;
                    goto L_4107d9;
                }
L_4107d9: ;
                g_pal_flags[p * 4] = g_pal_org_flags[p * 4];
            }
        }
        return;
    }
    for (p = 0; p < 256; p++) {
        if (g_pal_mask[p]) {
            if (a3 & 1) {
                g_pal[p * 4] = (255 - g_pal_org[p * 4]) * a2 / 255 + g_pal[p * 4];
                goto L_41086c;
            }
L_41086c: ;
            if (a3 & 2) {
                g_pal_g[p * 4] = (255 - g_pal_org_g[p * 4]) * a2 / 255 + g_pal_g[p * 4];
                goto L_4108b2;
            }
L_4108b2: ;
            if (a3 & 4) {
                g_pal_b[p * 4] = (255 - g_pal_org_b[p * 4]) * a2 / 255 + g_pal_b[p * 4];
                goto L_4108f8;
            }
L_4108f8: ;
            g_pal_flags[p * 4] = g_pal_org_flags[p * 4];
        }
    }
}

// FUNCTION 0x410916
int pal_tint_masked(int a1, int a2, int a3)
{
    int p;

    a2 &= 255;
    if (a3 & 8) {
        for (p = 0; p < 256; p++) {
            if (g_pal_mask[p]) {
                if (a3 & 1) {
                    g_pal[p * 4] = g_pal_org[p * 4] - g_pal_org[p * 4] * a2 / 255;
                } else {
                    g_pal[p * 4] = g_pal_org[p * 4];
                }
                if (a3 & 2) {
                    g_pal_g[p * 4] = g_pal_org_g[p * 4] - g_pal_org_g[p * 4] * a2 / 255;
                } else {
                    g_pal_g[p * 4] = g_pal_org_g[p * 4];
                }
                if (a3 & 4) {
                    g_pal_b[p * 4] = g_pal_org_b[p * 4] - g_pal_org_b[p * 4] * a2 / 255;
                } else {
                    g_pal_b[p * 4] = g_pal_org_b[p * 4];
                }
            }
            g_pal_flags[p * 4] = g_pal_org_flags[p * 4];
        }
        return;
    }
    for (p = 0; p < 256; p++) {
        if (g_pal_mask[p]) {
            if (a3 & 1) {
                g_pal[p * 4] = (255 - g_pal_org[p * 4]) * a2 / 255 + g_pal_org[p * 4];
            } else {
                g_pal[p * 4] = g_pal_org[p * 4];
            }
            if (a3 & 2) {
                g_pal_g[p * 4] = (255 - g_pal_org_g[p * 4]) * a2 / 255 + g_pal_org_g[p * 4];
            } else {
                g_pal_g[p * 4] = g_pal_org_g[p * 4];
            }
            if (a3 & 4) {
                g_pal_b[p * 4] = (255 - g_pal_org_b[p * 4]) * a2 / 255 + g_pal_org_b[p * 4];
            } else {
                g_pal_b[p * 4] = g_pal_org_b[p * 4];
            }
        }
        g_pal_flags[p * 4] = g_pal_org_flags[p * 4];
    }
}

// FUNCTION 0x410BD7
int pal_save(void)
{
    mem_copy((int)&g_pal_saved, (int)g_pal_org, 1024);
}

// FUNCTION 0x410BF9
int pal_restore(void)
{
    mem_copy((int)g_pal_org, (int)&g_pal_saved, 1024);
    mem_copy((int)g_pal, (int)&g_pal_saved, 1024);
    pal_apply();
}

// FUNCTION 0x410C37
int pal_get(int a1, int a2)
{
    if (a2 && a2 != 255) {
        a2--;
        *(char *)a1 = g_pal[a2 * 4];
        *(char *)(a1 + 1) = g_pal_g[a2 * 4];
        *(char *)(a1 + 2) = g_pal_b[a2 * 4];
        *(char *)(a1 + 3) = g_pal_flags[a2 * 4];
    }
}
