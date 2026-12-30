#include "match.h"
#include "state.h"

typedef struct { BYTE r, g, b, f; } Pal;

#define SHOW()                               \
    if (fade)                                \
        pal_cross(g_pal_target, pal, 1);     \
    pal_copy(g_pal_target, pal);             \
    pal_copy(g_pal_chr, pal);

#define GREY(p) (((short)((p).g * 59 + (p).b * 11 + (p).r * 30) + 50) / 100)

/* Changes the colours of the picture on screen: 0 = as they are, 1 = grey, 2 = red only, 3 = green only,
 * 4 = blue only, 5 = negative, 6 = two thirds as bright.  fade = show the change gradually. */

extern Pal g_pal_target[], g_pal_cg[], g_pal_chr[];
void chr_pal_for_bg(BYTE no, Pal *pal);
void pal_copy(Pal *d, Pal *s);
void pal_cross(Pal *from, Pal *to, BYTE wait);

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8,p_9,p_10,p_11,p_12,p_13,p_14,p_15,p_16;
// FUNCTION 0x40A6E0
void effect_start(BYTE no, BYTE fade)
{
    extern int q_2,q_1;
    BYTE v;     /* not used; without it two of the loops come out with other registers */
    Pal pal[16];
    short i;

    if (g_state.a54 != 0xFF && no != 0) {
        chr_pal_for_bg(g_state.a54 % 50, pal);
        g_pal_target[15].r = g_pal_target[15].g = g_pal_target[15].b = 0xFF;
    } else
        pal_copy(pal, g_pal_cg);
    if (no == 0) {
        SHOW()
    } else if (no == 1) {
        for (i = 0; i < 15; i++)
            pal[i].r = pal[i].g = pal[i].b = GREY(pal[i]);
        SHOW()
    } else if (no == 2) {
        for (i = 0; i < 15; i++) {
            pal[i].r = GREY(pal[i]);
            pal[i].b = 0;
            pal[i].g = 0;
        }
        SHOW()
    } else if (no == 3) {
        for (i = 0; i < 15; i++) {
            pal[i].g = GREY(pal[i]);
            pal[i].r = pal[i].b = 0;
        }
        SHOW()
    } else if (no == 4) {
        for (i = 0; i < 15; i++) {
            pal[i].b = GREY(pal[i]);
            pal[i].g = 0;
            pal[i].r = 0;
        }
        SHOW()
    } else if (no == 5) {
        for (i = 0; i < 15; i++) {
            pal[i].r = 255 - pal[i].r;
            pal[i].g = 255 - pal[i].g;
            pal[i].b = 255 - pal[i].b;
        }
        SHOW()
    } else if (no == 6) {
        for (i = 0; i < 15; i++) {
            pal[i].r = pal[i].r * 10 / 15;
            pal[i].g = pal[i].g * 10 / 15;
            pal[i].b = pal[i].b * 10 / 15;
        }
        SHOW()
    }
    g_state.effect_no = no;
}
