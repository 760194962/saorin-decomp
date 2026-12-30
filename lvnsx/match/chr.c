/* Pictures kept in memory, event pictures, dimmed palette */
#include "match.h"
#include "state.h"

typedef struct { BYTE r, g, b, f; } Pal;

extern HGLOBAL g_chr_image[8];
extern Pal     g_pal_target[16];
extern BYTE    g_pal_shown;
extern BYTE    g_pal_vis21[16][3], g_pal_vis28[16][3];
extern Pal     g_pal_chr[4];
extern WORD    g_chr_x[];

void    chr_free(BYTE no);
void    str_format(char *out, char *fmt, ...);
HGLOBAL pak_load(char *name, DWORD *size);
void    bg_free(void);
void    buffer_clear(HGLOBAL h);
int     lfg_draw(HGLOBAL dst, HGLOBAL src, int x, short y);
void    pal_copy(Pal *d, Pal *s);
void    pal_apply(void);
void    pal_black(void);
void    pal_fade_in(short n);
void    pal_fade_out(short n);

extern int ctx_vis_load_0,ctx_vis_load_1,ctx_vis_load_2,ctx_vis_load_3,ctx_vis_load_4,ctx_vis_load_5,ctx_vis_load_6,ctx_vis_load_7,ctx_vis_load_8,ctx_vis_load_9,ctx_vis_load_10,ctx_vis_load_11,ctx_vis_load_12,ctx_vis_load_13,ctx_vis_load_14;
// FUNCTION 0x4011B0
void pal_dim_in(int speed)
{
    Pal   save[16];
    short i;

    if (g_pal_shown == 0) {
        pal_copy(save, g_pal_target);
        for (i = 0; i < 15; i++) {
            g_pal_target[i].r = g_pal_target[i].r * 10 / 15;
            g_pal_target[i].g = g_pal_target[i].g * 10 / 15;
            g_pal_target[i].b = g_pal_target[i].b * 10 / 15;
        }
        if (g_skip)
            pal_apply();
        else
            pal_fade_in(speed);
        pal_copy(g_pal_target, save);
        g_pal_shown = 3;
    }
}

// FUNCTION 0x401270
void fade_out(int speed)
{
    Pal   save[16];
    short i;

    if (g_pal_shown != 0) {
        pal_copy(save, g_pal_target);
        for (i = 0; i < 15; i++) {
            g_pal_target[i].r = g_pal_target[i].r * 10 / 15;
            g_pal_target[i].g = g_pal_target[i].g * 10 / 15;
            g_pal_target[i].b = g_pal_target[i].b * 10 / 15;
        }
        if (g_skip)
            pal_black();
        else
            pal_fade_out(speed);
        pal_copy(g_pal_target, save);
        g_pal_shown = 0;
    }
}

extern Pal g_pal_cg[];
void effect_start(BYTE no, int a);

// FUNCTION 0x40EB70
void cg_load(WORD no)
{
    char    name[32];
    DWORD   size;
    HGLOBAL h;

    g_state.a54 = 0xFF;
    bg_free();
    g_state.a56 = 0xFF;
    if (g_state.cg_no != (BYTE)no) {
        g_state.cg_no = (BYTE)no;
        g_state.effect_no = 0;
        buffer_clear(g_back_buffer);
        if (no) {
            if (no < 80)
                g_state.flags[80 + (no >> 3)] |= 1 << (no & 7);
            str_format(name, "H%02d.LFG", no);
            h = pak_load(name, &size);
            lfg_draw(g_back_buffer, h, 0, 0);
            handle_free(&h);
            g_pal_target[15].r = g_pal_target[15].g = g_pal_target[15].b = 0xFF;
        }
        pal_copy(g_pal_cg, g_pal_target);
        if (g_state.flags[102]) {
            effect_start(g_state.flags[102], 0);
            g_state.flags[102] = 0;
        }
    }
}

extern int ctx_chr_load_0,ctx_chr_load_1,ctx_chr_load_2,ctx_chr_load_3,ctx_chr_load_4;
extern int ctx_chr_load_0,ctx_chr_load_1,ctx_chr_load_2,ctx_chr_load_3,ctx_chr_load_4,ctx_chr_load_5,ctx_chr_load_6,ctx_chr_load_7,ctx_chr_load_8;
extern int ctx_chr_load_0,ctx_chr_load_1,ctx_chr_load_2,ctx_chr_load_3,ctx_chr_load_4,ctx_chr_load_5,ctx_chr_load_6,ctx_chr_load_7,ctx_chr_load_8,ctx_chr_load_9,ctx_chr_load_10,ctx_chr_load_11,ctx_chr_load_12,ctx_chr_load_13,ctx_chr_load_14,ctx_chr_load_15,ctx_chr_load_16,ctx_chr_load_17;

// FUNCTION 0x40EC80
void vis_load(WORD no)
{
    char    name[32];
    DWORD   size;
    HGLOBAL h;

    g_state.a54 = 0xFF;
    bg_free();
    g_state.cg_no = 0xFF;
    if (g_state.a56 != (BYTE)no) {
        g_state.a56 = (BYTE)no;
        g_state.effect_no = 0;
        buffer_clear(g_back_buffer);
        if (no) {
            if (no < 80)
                g_state.flags[70 + (no >> 3)] |= 1 << (no & 7);
            str_format(name, "V%02d.LFG", no);
            h = pak_load(name, &size);
            lfg_draw(g_back_buffer, h, 0, 0);
            handle_free(&h);
            g_pal_target[15].r = g_pal_target[15].g = g_pal_target[15].b = 0xFF;
        }
        pal_copy(g_pal_cg, g_pal_target);
        if (g_state.flags[102]) {
            effect_start(g_state.flags[102], 0);
            g_state.flags[102] = 0;
        }
    }
}
