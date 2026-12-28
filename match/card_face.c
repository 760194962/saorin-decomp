#include <windows.h>

int rnd();
int spr_draw();
int timer_passed();
int timer_start();

extern int g_card_eyes[];
extern int g_card_mouth[];
extern int g_card_mouth_sad[];
extern int g_card_face_talking;
extern int g_card_face_blinking;
extern int g_card_mouth_step;
extern int g_card_face_type;
extern int g_card_eye_step;
extern int g_card_spr;
extern int g_card_cip;
extern int g_card_face_time;

// FUNCTION 0x42A370
int card_face_draw(void)
{
    int a;
    int b;
    int c;
    int p;

    p = g_card_spr;
    if ((unsigned)*(int *)p > 44) {
        a = *(int *)(p + 180);
        b = (unsigned)a / 2 * 2 + g_card_spr;
        spr_draw(448, 128, b, 0, 0, g_card_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
    switch (g_card_face_type) {
    case 0:
        if (g_card_eye_step >= 7) {
            g_card_eye_step = 0;
            g_card_face_blinking = 0;
        }
        c = g_card_eyes[g_card_eye_step];
        break;
    case 1:
        c = 50;
        break;
    case 2:
        c = 51;
        break;
    }
    if ((unsigned)*(int *)p > c) {
        a = *(int *)(p + c * 4 + 4);
        b = (unsigned)a / 2 * 2 + g_card_spr;
        spr_draw(448, 128, b, 0, 0, g_card_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
    switch (g_card_face_type) {
    case 0:
        if (g_card_mouth_step >= 24) {
            g_card_mouth_step = 0;
        }
        c = g_card_mouth[g_card_mouth_step];
        break;
    case 1:
        if (g_card_mouth_step >= 22) {
            g_card_mouth_step = 0;
        }
        c = g_card_mouth_sad[g_card_mouth_step];
        break;
    case 2:
        c = 10000;
        break;
    }
    if ((unsigned)*(int *)p > c) {
        a = *(int *)(p + c * 4 + 4);
        b = (unsigned)a / 2 * 2 + g_card_spr;
        spr_draw(448, 128, b, 0, 0, g_card_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
    if (g_card_face_blinking == 1) {
        g_card_eye_step++;
    }
    if (g_card_face_talking == 1) {
        g_card_mouth_step++;
    }
}

// FUNCTION 0x42A5EE
int card_face_set(int a1, int a2)
{
    switch (a1) {
    case 0:
        break;
    case 1:
        g_card_face_type = 0;
        break;
    case 2:
        g_card_face_type = 1;
        break;
    case 3:
        g_card_face_type = 2;
        break;
    }
    if (!a2) {
        g_card_face_talking = 0;
        g_card_mouth_step = 0;
    } else {
        g_card_face_talking = 1;
    }
    if (a1) {
        g_card_eye_step = 0;
    }
}

// FUNCTION 0x42A6A3
int card_face_blink(void)
{
    if (!g_card_face_blinking) {
        if (timer_passed(500, g_card_face_time) == 1) {
            if ((unsigned)((unsigned)rnd(2) % 100) <= 15) {
                g_card_face_blinking = 1;
                return 1;
            }
            timer_start((int)&g_card_face_time);
        }
        return 0;
    }
    return 1;
}
