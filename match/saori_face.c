#include <windows.h>

int rnd();
int spr_draw();
int timer_passed();
int timer_start();

extern int g_face_eyes[];
extern int g_face_mouth[];
extern int g_face_talking;
extern int g_face_blinking;
extern int g_face_mouth_step;
extern int g_face_type;
extern int g_face_eye_step;
extern int g_cd_mode;
extern int g_menu_spr;
extern int g_menu_cip;
extern int g_face_time;

// FUNCTION 0x429940
int face_draw(void)
{
    int p;
    int a;
    int b;

    p = g_menu_spr;
    if ((unsigned)*(int *)p > 4) {
        a = *(int *)(p + 20);
        b = (unsigned)a / 2 * 2 + g_menu_spr;
        spr_draw(496, 176, b, 0, 0, g_menu_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
    switch (g_face_type) {
    case 0:
        if (g_face_eye_step >= 6) {
            g_face_eye_step = 0;
            g_face_blinking = 0;
        }
        if ((unsigned)g_face_eyes[g_face_eye_step] < *(int *)p) {
            a = *(int *)(p + g_face_eyes[g_face_eye_step] * 4 + 4);
            b = (unsigned)a / 2 * 2 + g_menu_spr;
            spr_draw(496, 176, b, 0, 0, g_menu_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
        }
        break;
    }
    switch (g_face_type) {
    case 0:
        if (g_face_mouth_step >= 41) {
            g_face_mouth_step = 0;
        }
        if ((unsigned)g_face_mouth[g_face_mouth_step] < *(int *)p) {
            a = *(int *)(p + g_face_mouth[g_face_mouth_step] * 4 + 4);
            b = (unsigned)a / 2 * 2 + g_menu_spr;
            spr_draw(496, 176, b, 0, 0, g_menu_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
        }
        break;
    }
    if (g_face_blinking == 1) {
        g_face_eye_step++;
    }
    if (!g_cd_mode && g_face_talking == 1) {
        g_face_mouth_step++;
    }
}

// FUNCTION 0x429B57
int face_set(int a1, int a2)
{
    switch (a1) {
    case 0:
        break;
    case 1:
        g_face_type = 0;
        break;
    }
    if (!a2) {
        g_face_talking = 0;
        g_face_mouth_step = 0;
    } else {
        g_face_talking = 1;
    }
    if (a1) {
        g_face_eye_step = 0;
    }
}

// FUNCTION 0x429BE3
int face_blink(void)
{
    if (!g_face_blinking) {
        if (timer_passed(500, g_face_time) == 1) {
            if ((unsigned)((unsigned)rnd(2) % 100) <= 15) {
                g_face_blinking = 1;
                return 1;
            }
            timer_start((int)&g_face_time);
        }
        return 0;
    }
    return 1;
}
