#include "match.h"
#include "state.h"

typedef struct { BYTE r, g, b, f; } Pal;

extern HGLOBAL g_bg_image[1];
extern Pal     g_pal_target[16], g_pal_chr[16], g_pal_cg[16], g_pal_before[16];
extern BYTE    g_bg_colours[];

HGLOBAL pak_load(char *name, DWORD *size);
HGLOBAL mem_alloc(DWORD size, char *tag);
int     lfg_draw(HGLOBAL dst, HGLOBAL src, short x, short y);
void    str_format(char *out, char *fmt, ...);
void    pal_copy(Pal *dst, Pal *src);
void    buffer_clear(HGLOBAL h);
void    buffer_to_raw(HGLOBAL d, HGLOBAL s);
void    bg_restore(BYTE pos);
void    chr_pal_for_bg(BYTE no, Pal *pal);
void    effect_start(BYTE no, BYTE now);

/* Background `no` into the back buffer, without characters.  Several numbers share a picture and differ in colours only;
 * 0xFE is plain white.  flags[102] is an effect that was waiting for the next background. */
// FUNCTION 0x40A120
void bg_load(BYTE no)
{
    char    name[32];
    DWORD   size;
    HGLOBAL h;
    short   old, n, i;

    pal_copy(g_pal_before, g_pal_target);
    g_state.cg_no = g_state.a56 = 0xFF;
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.chr2_r = g_state.chr2_c = g_state.chr2_l = 0xFF;
    g_state.effect_no = 0;
    n = g_bg_colours[no * 10];
    old = 0xFF;
    if (g_state.bg_no != 0xFF)
        old = g_bg_colours[g_state.bg_no * 10];
    g_state.bg_no = no;
    if (n == old) {
        bg_restore(0);
        chr_pal_for_bg(no, g_pal_target);
    } else {
        if (g_bg_image[0])
            handle_free(&g_bg_image[0]);
        if (n == 0) {
            chr_pal_for_bg(no, g_pal_target);
            buffer_clear(g_back_buffer);
        } else if (no == 0xFE) {
            for (i = 0; i < 16; i++)
                g_pal_target[i].r = g_pal_target[i].g = g_pal_target[i].b = 0xFF;
            buffer_clear(g_back_buffer);
        } else {
            str_format(name, "S%02d.LFG", n);
            h = pak_load(name, &size);
            buffer_clear(g_back_buffer);
            lfg_draw(g_back_buffer, h, 0, 0);
            handle_free(&h);
            chr_pal_for_bg(no, g_pal_target);
        }
        g_bg_image[0] = mem_alloc(256000, "BACK GRP");
        buffer_to_raw(g_bg_image[0], g_back_buffer);
    }
    g_state.a54 = no;
    g_pal_target[15].r = g_pal_target[15].g = g_pal_target[15].b = 0xFF;
    pal_copy(g_pal_chr, g_pal_target);
    pal_copy(g_pal_cg, g_pal_target);
    if (g_state.flags[102]) {
        effect_start(g_state.flags[102], 0);
        g_state.flags[102] = 0;
    }
}
