/* Backgrounds, and the values everything starts from */
#include "match.h"
#include "state.h"

typedef struct { BYTE r, g, b, f; } Pal;
typedef struct { BYTE no, pal[3][3]; } BgEntry;

extern HGLOBAL g_bg_image[1], g_chr_image[8];    /* an array (or a struct): the code never keeps it in a register */
extern Pal     g_pal_target[16], g_pal_chr[16], g_pal_blank[16];
extern BgEntry g_bg_table[];
extern WORD    g_41BB12, g_41BB10, g_mode, g_41BAEC, g_rand_used, g_41BDAE;
extern WORD    g_skip_on, g_se_on, g_music_on, g_msg_end, g_view_w, g_view_h, g_window_w, g_window_h;
extern HGLOBAL g_41BD40, g_418958, g_41895C, g_knj, g_font, g_mem_418954, g_se_data, g_scn_text, g_scn_event;
extern BYTE    g_keys, g_keys_hit, g_pal_shown, g_41BD3B, g_save_valid;

HGLOBAL pak_load(char *name, DWORD *size);
HGLOBAL mem_alloc(DWORD size, char *tag);
int     lfg_draw(HGLOBAL dst, HGLOBAL src, short x, short y);
void    str_format(char *out, char *fmt, ...);
void    pal_copy(Pal *dst, Pal *src);
void    buffer_clear(HGLOBAL h);
void    buffer_to_raw(HGLOBAL d, HGLOBAL s);
void    raw_to_buffer(HGLOBAL d, HGLOBAL s);
void    raw_to_buffer_half(HGLOBAL d, HGLOBAL s, int x);
void    bg_restore(BYTE pos);

extern int ctx_bg_load_0,ctx_bg_load_1,ctx_bg_load_2,ctx_bg_load_3,ctx_bg_load_4,ctx_bg_load_5,ctx_bg_load_6,ctx_bg_load_7,ctx_bg_load_8,ctx_bg_load_9,ctx_bg_load_10;
extern int ctx_bg_load_0,ctx_bg_load_1,ctx_bg_load_2,ctx_bg_load_3,ctx_bg_load_4,ctx_bg_load_5,ctx_bg_load_6,ctx_bg_load_7,ctx_bg_load_8,ctx_bg_load_9,ctx_bg_load_10,ctx_bg_load_11,ctx_bg_load_12,ctx_bg_load_13,ctx_bg_load_14,ctx_bg_load_15,ctx_bg_load_16;
// FUNCTION 0x40A340
void bg_restore(BYTE pos)
{
    pal_copy(g_pal_target, g_pal_chr);
    if (g_bg_image[0]) {
        switch (pos) {
        case 0:
            raw_to_buffer(g_back_buffer, g_bg_image[0]);
            g_state.a54 = g_state.bg_no;
            g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
            g_state.chr2_r = g_state.chr2_c = g_state.chr2_l = 0xFF;
            break;
        case 1:
            raw_to_buffer_half(g_back_buffer, g_bg_image[0], 0);
            g_state.chr_r = 0xFF;
            g_state.chr2_r = 0xFF;
            break;
        case 2:
            raw_to_buffer_half(g_back_buffer, g_bg_image[0], 320);
            g_state.chr_c = 0xFF;
            g_state.chr2_c = 0xFF;
            break;
        case 3:
            raw_to_buffer_half(g_back_buffer, g_bg_image[0], 160);
            g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
            g_state.chr2_r = g_state.chr2_c = g_state.chr2_l = 0xFF;
            break;
        }
        pal_copy(g_pal_target, g_pal_chr);
    } else {
        buffer_clear(g_back_buffer);
    }
}
