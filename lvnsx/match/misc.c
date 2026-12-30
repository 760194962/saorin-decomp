#include "match.h"
#include "state.h"

extern char *g_title_items[], g_title_flags[];
extern char *g_save_cur, *g_save_a, *g_save_b;
extern BYTE  g_save_valid;
extern HGLOBAL g_scn_event, g_scn_text, g_font, g_bg_image;
extern WORD  g_input_flags;

int  menu_run(char *flags, int n, char **items, int def, int a, int b);
void fade_out(void);
void screen_clear_front(HGLOBAL h);
void buffer_clear(HGLOBAL h);
void trans_a(void);
void trans_b(void);
void buffer_copy(HGLOBAL d, HGLOBAL s);
void present_all(int now);
void pal_black(void);
void pal_fade_in(int n);
void rect_fill(HGLOBAL h, int x0, int y0, int x1, int y1, short col);

// FUNCTION 0x401D80
void scn_free(BYTE no)
{
    if (g_state.scn_no != no) {
        handle_free(&g_scn_event);
        handle_free(&g_scn_text);
        g_state.scn_no = 0xFF;
    }
}

// FUNCTION 0x402840
void trans_cut(void)
{
    buffer_copy(g_front_buffer, g_back_buffer);
    present_all(0);
}

// FUNCTION 0x406190
void trans_cut_fade(void)
{
    pal_black();
    buffer_copy(g_front_buffer, g_back_buffer);
    present_all(0);
    pump_messages();
    pal_fade_in(1);
}

// FUNCTION 0x40A460
void bg_free(void)
{
    handle_free(&g_bg_image);
    g_state.bg_no = 0xFF;
}

// FUNCTION 0x40A480
void bg_fill(WORD col)
{
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    rect_fill(g_back_buffer, 0, 0, 639, 399, (short)(col & 15));
}

// FUNCTION 0x40B350
void nop_401980(void)
{
}

// FUNCTION 0x40B810
char ret_zero(void)
{
    return 0;
}

// FUNCTION 0x40BE60
void rect_grow(RECT *r, int x0, int y0, int x1, int y1)
{
    if (r->left > x0)
        r->left = x0;
    if (r->top > y0)
        r->top = y0;
    if (r->right < x1)
        r->right = x1;
    if (r->bottom < y1)
        r->bottom = y1;
}

extern int ctx_wait_ticks_0,ctx_wait_ticks_1,ctx_wait_ticks_2,ctx_wait_ticks_3,ctx_wait_ticks_4,ctx_wait_ticks_5,ctx_wait_ticks_6,ctx_wait_ticks_7,ctx_wait_ticks_8,ctx_wait_ticks_9,ctx_wait_ticks_10,ctx_wait_ticks_11,ctx_wait_ticks_12,ctx_wait_ticks_13;

// FUNCTION 0x40C450
void input_clear(void)
{
    g_input_flags = 0;
}

// FUNCTION 0x40E430
void font_free(void)
{
    handle_free(&g_font);
}

// FUNCTION 0x40E7A0
void state_keep_b(void)
{
    short i;

    for (i = 0; i < 4206u; i++)
        g_save_b[i] = g_save_cur[i];
}

// FUNCTION 0x40E7D0
void state_keep_a(void)
{
    short i;

    for (i = 0; i < 4206u; i++)
        g_save_a[i] = g_save_cur[i];
    g_save_valid = 1;
}

