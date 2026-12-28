#include <windows.h>

extern int pad0, pad1, pad2;     // moves the symbols that follow in the compiler's memory

int pal_fade();
int pal_flush();
int pal_mask_all();
int pal_mask_off();
int pal_mask_on();
int pal_realize();
int pal_tint_masked();
int timer_passed();
int timer_start();

extern int g_pal_sem;
extern int g_text_dc;
extern int g_screen_lit;
extern int g_fading;
extern int g_scene_level;
extern int g_scene_dark;

// FUNCTION 0x409820
int fade_in(int a1)
{
    int p;
    int a;

    WaitForSingleObject(g_pal_sem, -1);
    pal_mask_all(1);
    for (a = 255; a >= 0; a -= 5) {
        timer_start((int)&p);
        pal_fade(g_text_dc, a, 15);
        while (1) {
            if (timer_passed(a1, p) == 1) {
                break;
            }
        }
    }
    g_fading = 0;
    g_screen_lit = 1;
    ReleaseSemaphore(g_pal_sem, 1, 0);
}

// FUNCTION 0x4098CC
int fade_out(int a1)
{
    int p;
    int a;

    WaitForSingleObject(g_pal_sem, -1);
    pal_mask_all(1);
    for (a = 0; a <= 255; a += 5) {
        timer_start((int)&p);
        pal_fade(g_text_dc, a, 15);
        while (1) {
            if (timer_passed(a1, p) == 1) {
                break;
            }
        }
    }
    g_fading = 0;
    g_screen_lit = 0;
    ReleaseSemaphore(g_pal_sem, 1, 0);
}

// FUNCTION 0x40997B
int fade_in_white(int a1)
{
    int p;
    int a;

    WaitForSingleObject(g_pal_sem, -1);
    pal_mask_all(1);
    for (a = 255; a >= 0; a -= 5) {
        timer_start((int)&p);
        pal_fade(g_text_dc, a, 7);
        while (1) {
            if (timer_passed(a1, p) == 1) {
                break;
            }
        }
    }
    g_fading = 0;
    g_screen_lit = 1;
    ReleaseSemaphore(g_pal_sem, 1, 0);
}

// FUNCTION 0x409A27
int fade_out_white(int a1)
{
    int p;
    int a;

    WaitForSingleObject(g_pal_sem, -1);
    pal_mask_all(1);
    for (a = 0; a <= 255; a += 5) {
        timer_start((int)&p);
        pal_fade(g_text_dc, a, 7);
        while (1) {
            if (timer_passed(a1, p) == 1) {
                break;
            }
        }
    }
    g_fading = 0;
    g_screen_lit = 0;
    ReleaseSemaphore(g_pal_sem, 1, 0);
}

// FUNCTION 0x409AD6
int fade_scene_to(int a1, int a2, int a3)
{
    int a;
    int p;

    WaitForSingleObject(g_pal_sem, -1);
    pal_mask_all(0);
    for (a = 16; a < 48; a++) {
        pal_mask_on(a);
    }
    g_scene_level -= g_scene_level % 5;
    a1 -= a1 % 5;
    pal_tint_masked(g_text_dc, 0, 15);
    if (g_scene_dark == 1 && a2 == 1) {
        if (g_scene_level <= a1) {
            for (a = g_scene_level; a <= a1; a += 5) {
                timer_start((int)&p);
                pal_fade(g_text_dc, a, 15);
                while (1) {
                    if (timer_passed(a3, p) == 1) {
                        break;
                    }
                }
            }
        } else {
            for (a = g_scene_level; a >= a1; a -= 5) {
                timer_start((int)&p);
                pal_fade(g_text_dc, a, 15);
                while (1) {
                    if (timer_passed(a3, p) == 1) {
                        break;
                    }
                }
            }
        }
    } else if (!g_scene_dark && !a2) {
        if (g_scene_level <= a1) {
            for (a = g_scene_level; a <= a1; a += 5) {
                timer_start((int)&p);
                pal_fade(g_text_dc, a, 7);
                while (1) {
                    if (timer_passed(a3, p) == 1) {
                        break;
                    }
                }
            }
        } else {
            for (a = g_scene_level; a >= a1; a -= 5) {
                timer_start((int)&p);
                pal_fade(g_text_dc, a, 7);
                while (1) {
                    if (timer_passed(a3, p) == 1) {
                        break;
                    }
                }
            }
        }
    } else if (g_scene_dark == 1 && !a2) {
        for (a = g_scene_level; a >= 0; a -= 5) {
            timer_start((int)&p);
            pal_fade(g_text_dc, a, 15);
            while (1) {
                if (timer_passed(a3, p) == 1) {
                    break;
                }
            }
        }
        for (a = 0; a <= a1; a += 5) {
            timer_start((int)&p);
            pal_fade(g_text_dc, a, 7);
            while (1) {
                if (timer_passed(a3, p) == 1) {
                    break;
                }
            }
        }
    } else if (!g_scene_dark && a2 == 1) {
        for (a = g_scene_level; a >= 0; a -= 5) {
            timer_start((int)&p);
            pal_fade(g_text_dc, a, 7);
            while (1) {
                if (timer_passed(a3, p) == 1) {
                    break;
                }
            }
        }
        for (a = 0; a <= a1; a += 5) {
            timer_start((int)&p);
            pal_fade(g_text_dc, a, 15);
            while (1) {
                if (timer_passed(a3, p) == 1) {
                    break;
                }
            }
        }
    }
    g_scene_level = a1;
    g_scene_dark = a2;
    if (g_scene_dark == 1) {
        pal_tint_masked(g_text_dc, g_scene_level, 15);
    } else {
        pal_tint_masked(g_text_dc, g_scene_level, 7);
    }
    pal_flush();
    pal_realize(g_text_dc);
    g_fading = 0;
    ReleaseSemaphore(g_pal_sem, 1, 0);
}

// FUNCTION 0x409F95
int pal_apply(void)
{
    WaitForSingleObject(g_pal_sem, -1);
    pal_flush();
    pal_realize(g_text_dc);
    g_fading = 0;
    ReleaseSemaphore(g_pal_sem, 1, 0);
}

// FUNCTION 0x409FDB
int fade_flash(int a1, int a2, int a3, int a4, int a5)
{
    int p;

    WaitForSingleObject(g_pal_sem, -1);
    pal_mask_all(0);
    if (a1) {
        for (p = 48; p <= 63; p++) {
            pal_mask_on(p);
        }
    }
    if (a2) {
        for (p = 64; p <= 79; p++) {
            pal_mask_on(p);
        }
    }
    if (a3) {
        for (p = 80; p <= 95; p++) {
            pal_mask_on(p);
        }
    }
    if (a4) {
        for (p = 96; p <= 111; p++) {
            pal_mask_on(p);
        }
    }
    for (p = 0; p <= 200; p += 50) {
        pal_fade(g_text_dc, p, 7);
    }
    Sleep(a5);
    for (p = 200; p >= 0; p -= 50) {
        pal_fade(g_text_dc, p, 7);
    }
    g_fading = 0;
    ReleaseSemaphore(g_pal_sem, 1, 0);
}

// FUNCTION 0x40A15E
int fade_in_groups(int a1, int a2, int a3, int a4, int a5)
{
    int p;
    int a;

    WaitForSingleObject(g_pal_sem, -1);
    pal_mask_all(1);
    if (a1) {
        for (a = 48; a <= 63; a++) {
            pal_mask_off(a);
        }
    }
    if (a2) {
        for (a = 64; a <= 79; a++) {
            pal_mask_off(a);
        }
    }
    if (a3) {
        for (a = 80; a <= 95; a++) {
            pal_mask_off(a);
        }
    }
    if (a4) {
        for (a = 96; a <= 111; a++) {
            pal_mask_off(a);
        }
    }
    for (a = 255; a >= 0; a -= 5) {
        timer_start((int)&p);
        pal_fade(g_text_dc, a, 15);
        while (1) {
            if (timer_passed(a5, p) == 1) {
                break;
            }
        }
    }
    g_fading = 0;
    g_screen_lit = 1;
    ReleaseSemaphore(g_pal_sem, 1, 0);
}

// FUNCTION 0x40A2DA
int fade_out_groups(int a1, int a2, int a3, int a4, int a5)
{
    int p;
    int a;

    WaitForSingleObject(g_pal_sem, -1);
    pal_mask_all(1);
    if (a1) {
        for (a = 48; a <= 63; a++) {
            pal_mask_off(a);
        }
    }
    if (a2) {
        for (a = 64; a <= 79; a++) {
            pal_mask_off(a);
        }
    }
    if (a3) {
        for (a = 80; a <= 95; a++) {
            pal_mask_off(a);
        }
    }
    if (a4) {
        for (a = 96; a <= 111; a++) {
            pal_mask_off(a);
        }
    }
    for (a = 0; a <= 255; a += 5) {
        timer_start((int)&p);
        pal_fade(g_text_dc, a, 15);
        while (1) {
            if (timer_passed(a5, p) == 1) {
                break;
            }
        }
    }
    g_fading = 0;
    g_screen_lit = 0;
    ReleaseSemaphore(g_pal_sem, 1, 0);
}
