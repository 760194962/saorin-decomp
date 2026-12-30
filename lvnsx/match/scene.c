/* Taking the picture off the screen: what trans_out() calls for the plain effects */
#include "match.h"
#include "state.h"

extern BYTE g_pal_shown;

void pal_fade_out(short n);
void fade_out(int speed);
void screen_clear_front(HGLOBAL h);
void buffer_clear(HGLOBAL h);
void rect_fill(HGLOBAL h, int x0, int y0, int x1, int y1, short col);
void trans_a(void);
void trans_b(void);
void present_all(int now);

// FUNCTION 0x40EFD0
void scene_clear(void)
{
    if (g_pal_shown == 1)
        pal_fade_out(1);
    else
        fade_out(1);
    screen_clear_front(g_front_buffer);
    buffer_clear(g_back_buffer);
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.chr2_r = g_state.chr2_c = g_state.chr2_l = 0xFF;
}

/* While an effect is on, the empty screen is colour 16, not 0 */
// FUNCTION 0x40F9E0
void scene_clear_a(void)
{
    if (g_state.effect_no == 0)
        buffer_clear(g_back_buffer);
    else
        rect_fill(g_back_buffer, 0, 0, 639, 399, 16);
    trans_a();
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.chr2_r = g_state.chr2_c = g_state.chr2_l = 0xFF;
}

// FUNCTION 0x40FA40
void scene_clear_b(void)
{
    if (g_state.effect_no == 0)
        buffer_clear(g_back_buffer);
    else
        rect_fill(g_back_buffer, 0, 0, 639, 399, 16);
    trans_b();
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.chr2_r = g_state.chr2_c = g_state.chr2_l = 0xFF;
}

// FUNCTION 0x40FF10
void scene_clear_now(void)
{
    if (g_state.effect_no == 0) {
        screen_clear_front(g_front_buffer);
        buffer_clear(g_back_buffer);
    } else {
        rect_fill(g_front_buffer, 0, 0, 639, 399, 16);
        rect_fill(g_back_buffer, 0, 0, 639, 399, 16);
        present_all(0);
    }
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.chr2_r = g_state.chr2_c = g_state.chr2_l = 0xFF;
}

// FUNCTION 0x410670
void scene_clear2(void)
{
    if (g_pal_shown == 1)
        pal_fade_out(4);
    else
        fade_out(4);
    screen_clear_front(g_front_buffer);
    buffer_clear(g_back_buffer);
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.chr2_r = g_state.chr2_c = g_state.chr2_l = 0xFF;
}
