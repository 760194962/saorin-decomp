/* The values everything starts from */
#include "match.h"
#include "state.h"

typedef struct { BYTE r, g, b, f; } Pal;

extern State   g_keep_b;
extern HGLOBAL g_bg_image, g_knj, g_font, g_mem_41C848, g_se_data, g_scn_text, g_scn_event;
extern HGLOBAL g_4192D0, g_41C654, g_4192FC;
extern Pal     g_pal_target[], g_pal_chr[], g_pal_before[], g_pal_saved[], g_pal_day[16], g_pal_night[16];
extern WORD    g_41C7C0, g_41C8D8, g_41C650, g_41C8D0, g_text_speed, g_mode, g_rand_used, g_skip;
extern WORD    g_skip_on, g_se_on, g_music_on, g_msg_end, g_view_w, g_view_h;
extern volatile WORD g_window_w, g_window_h;
extern BYTE    g_keys, g_keys_hit, g_pal_shown, g_41C836, g_save_valid;

void pal_copy(Pal *d, Pal *s);

/* Also turns the two 16-colour palettes of the people from 0-15 into 0-255 */
// FUNCTION 0x40B940
void state_reset(void)
{
    int i;

    g_41C7C0 = 1;
    g_41C8D8 = 0;
    g_skip_on = 0;
    g_se_on = 1;
    g_music_on = 1;
    g_msg_end = 0;
    g_view_w = 640;
    g_window_w = 640;
    g_41C650 = 0;
    g_view_h = 400;
    g_keys_hit = 0;
    g_window_h = 400;
    g_keys = 0;
    g_mode = 0;
    g_4192D0 = 0;
    g_skip = 0;
    g_41C654 = 0;
    g_41C8D0 = 0;
    g_pal_shown = 0;
    g_rand_used = 0;
    g_41C836 = 0;
    g_text_speed = 3;
    g_4192FC = 0;
    g_bg_image = 0;
    g_knj = 0;
    g_font = 0;
    g_mem_41C848 = 0;
    g_se_data = 0;
    g_scn_text = 0;
    g_scn_event = 0;
    g_state.cg_no = 0xFF;
    g_state.a56 = 0xFF;
    g_state.bg_no = 0xFF;
    g_state.a54 = 0xFF;
    g_state.chr_l = 0xFF;
    g_state.chr_c = 0xFF;
    g_state.chr_r = 0xFF;
    g_state.chr2_l = 0xFF;
    g_state.chr2_c = 0xFF;
    g_state.chr2_r = 0xFF;
    g_state.a176 = 0;
    g_state.log_count = 0;
    g_save_valid = 0;
    g_state.se_no = 0xFF;
    g_state.se_playing = 0;
    memset(g_state.flags, 0, 128);
    memset(g_keep_b.flags, 0, 128);
    for (i = 0; i < 16; i++) {
        g_pal_day[i].r = g_pal_day[i].r * 255 / 15;
        g_pal_day[i].g = g_pal_day[i].g * 255 / 15;
        g_pal_day[i].b = g_pal_day[i].b * 255 / 15;
        g_pal_night[i].r = g_pal_night[i].r * 255 / 15;
        g_pal_night[i].g = g_pal_night[i].g * 255 / 15;
        g_pal_night[i].b = g_pal_night[i].b * 255 / 15;
    }
    pal_copy(g_pal_chr, g_pal_target);
    pal_copy(g_pal_before, g_pal_target);
    pal_copy(g_pal_saved, g_pal_target);
}
