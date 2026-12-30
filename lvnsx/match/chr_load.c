#include "match.h"
#include "state.h"

typedef struct { BYTE r, g, b, f; } Pal;

extern Pal  g_pal_target[16], g_pal_chr[4];
extern Pal  g_pal_day[], g_pal_night[];
extern WORD g_chr_pos_x[];
extern BYTE g_bg_colours[];

void    str_format(char *out, char *fmt, ...);
HGLOBAL pak_load(char *name, DWORD *size);
int     lfg_draw(HGLOBAL dst, HGLOBAL src, short x, short y);
void    pal_copy(Pal *d, Pal *s);
void    chr_order_pack(void);

/* Draws character picture `no` at position `pos` (0 right, 1 centre, 2 left) of the back buffer, on top of the others */
// FUNCTION 0x407AA0
void chr_load(BYTE pos, BYTE no)
{
    char    name[256];
    DWORD   size;
    HGLOBAL h;

    if (no == 0xFF)
        return;
    str_format(name, "C%02x.LFG", no);
    h = pak_load(name, &size);
    lfg_draw(g_back_buffer, h, g_chr_pos_x[pos], 0);
    handle_free(&h);
    pal_copy(g_pal_target, g_pal_chr);
    g_pal_target[15].b = 0xFF;
    g_pal_target[15].g = 0xFF;
    g_pal_target[15].r = 0xFF;
    (&g_state.chr_r)[pos] = no;
    (&g_state.chr2_r)[pos] = 0xFF;
    chr_order_pack();
    (&g_state.chr2_r)[pos] = 2;
}

/* The palette the characters get in front of background `no`: one of two sets of 16, then three colours of the background's own */
// FUNCTION 0x40A610
void chr_pal_for_bg(BYTE no, Pal *pal)
{
    short i;
    int   k;

    if (no >= 100 && (no < 150 || no == 197))
        pal_copy(pal, g_pal_night);
    else
        pal_copy(pal, g_pal_day);
    for (i = 0; i < 3; i++) {
        k = no * 10 + i * 3;
        pal[i + 1].r = g_bg_colours[k + 1] * 255u / 15;
        pal[i + 1].g = g_bg_colours[k + 2] * 255u / 15;
        pal[i + 1].b = g_bg_colours[k + 3] * 255u / 15;
        pal[i + 1].f = 1;
    }
    pal[0].r = pal[0].g = pal[0].b = 0;
}
