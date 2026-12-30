#include "match3.h"

extern WORD g_client_w;
extern short g_frame_h;
extern PALETTEENTRY g_pal_saved[];
extern short g_frame_w;
extern BITMAPINFO *g_front_bmi;
extern WORD g_auto_skip;
extern WORD g_pal_steps;
extern WORD g_fb_height;
extern WORD g_weather_erase;
extern WORD g_dither4x4[16];
#include "state.h"
extern HWND g_hwnd;
extern signed char  g_tile_path[120];
extern WORD g_window_mode;
extern WORD g_col_x_show[3];
extern WORD g_col_x_wipe[3];
extern BYTE g_disp_state;
extern signed char  g_tile_path_in[120];
extern WORD g_bpp;
extern WORD g_client_h;
extern int g_drip_curve[20];
extern DWORD g_chr_pal_slot[2];
extern WORD g_in_transition;
extern WORD g_can_skip;
extern WORD g_col_x_blinds[3];
extern WORD g_weather_draw_only;
extern PALETTEENTRY g_pal_disp[];
extern WORD g_fb_width;
extern WORD g_force_fade;
extern HPALETTE g_hpal;
extern PALETTEENTRY g_pal_cur[];
extern WORD g_random_flag;
extern BYTE *g_front_pixels;
extern int g_melt_curve[20];
extern WORD g_game_mode;
extern short g_caption_h;

/* Transitions in, from black, and the plain and dithered copies to the window. */

short sin_half_deg(WORD angle);
short cos_half_deg(WORD angle);
void  buf_fill_rect(HGLOBAL h, short x0, short y0, short x1, short y1, WORD colour);
void  pal_set_entry(PALETTEENTRY *p, BYTE r, BYTE g, BYTE b);
void  pal_scale_all(short scale, short white);
void  screen_fill(WORD colour);
void  show_back_col(BYTE slot);
HGLOBAL mem_alloc(DWORD size, char *tag);
void  handle_free(HGLOBAL *h);
DWORD tick(void);
void  wait_since(DWORD t0, short n);
WORD  random_byte(short n);
void  rect_set(RECT *r, int left, int top, int right, int bottom);
void  rect_expand(RECT *r, int left, int top, int right, int bottom);
void  buf_clear_show(HGLOBAL h);
void  fill_buffer(HGLOBAL h);
void  buffer_copy(HGLOBAL dst, HGLOBAL src);
void  present_all(RECT *dirty);
void  weather_redraw(void);
void  show_back(void);
void  chr_blinds_all(void);
void  pal_save(void);
void  pal_apply(void);
void  pal_black(void);
void  pal_fade_to_black(short units);
void  pal_fade_in(short units);
void  pal_fade_dim_to_black(int units);
void  pal_crossfade(PALETTEENTRY *from, PALETTEENTRY *to, int units);
void  trans_in_dither(void);
void  trans_in_fade(void);
void  trans_in_1(void);
void  trans_in_2(void);
void  trans_in_3(void);
void  trans_in_4(void);
void  trans_in_5(void);
void  trans_in_6(void);
void  trans_in_7(void);
void  trans_in_8(void);
void  trans_in_9(void);
void  trans_in_10(void);
void  trans_in_11(void);
void  trans_in_12(void);
void  trans_in_13(void);
void  trans_in_18(void);
void  trans_in_30(void);
void  trans_in_31(void);
void  trans_in_slide(int dir, int units);
void  trans_in_push(int dir, int units);

#define DIB_PIXELS 0x428
#define TILE_OFFSET(x, y) ((479 - (y) * 16) * 640 + (x) * 16)
#define SHOW_STEP(n) (g_bpp <= 8 || ((n) & 1))
#define SHOW_EVEN(n) (g_bpp <= 8 || ((n) & 1) == 0)

/* Weather is drawn into the front buffer, so effects take it out and put it
 * back around every step. */
#define WEATHER_ERASE() { g_weather_erase = 1; weather_redraw(); }
#define WEATHER_DRAW(w) { g_state.weather = w; g_weather_draw_only = 1; weather_redraw(); }
#define WEATHER_ERASE_AGAIN(w) { g_state.weather = w; g_weather_erase = 1; weather_redraw(); }
#define SHOW_FRONT(w, rect)                 \
    if (w) {                                \
        WEATHER_DRAW(w)                     \
        present_all(NULL);           \
        WEATHER_ERASE_AGAIN(w)              \
    } else {                                \
        present_all(rect);           \
    }
#define SHOW_FRONT_THEN_WAIT(w, rect, t0, n) \
    if (w) {                                \
        WEATHER_DRAW(w)                     \
        present_all(NULL);           \
        WEATHER_ERASE_AGAIN(w)              \
        wait_since(t0, n);                  \
    } else {                                \
        present_all(rect);           \
        wait_since(t0, n);                  \
    }
#define SHOW_FRONT_WAIT(w, step, t0, n)     \
    if (w) {                                \
        WEATHER_DRAW(w)                     \
        if (SHOW_STEP(step))                \
            present_all(NULL);       \
        WEATHER_ERASE_AGAIN(w)              \
        if (SHOW_STEP(step))                \
            wait_since(t0, n);              \
    } else if (SHOW_STEP(step)) {           \
        present_all(NULL);           \
        wait_since(t0, n);                  \
    }
#define SHOW_FRONT_WAIT_EVEN(w, step, t0, n)     \
    if (w) {                                \
        WEATHER_DRAW(w)                     \
        if (SHOW_EVEN(step))                \
            present_all(NULL);       \
        WEATHER_ERASE_AGAIN(w)              \
        if (SHOW_EVEN(step))                \
            wait_since(t0, n);              \
    } else if (SHOW_EVEN(step)) {           \
        present_all(NULL);           \
        wait_since(t0, n);                  \
    }
#define CLEAR_CHARACTERS()                          \
    for (n = 0; n < 6; n++) {                       \
        g_state.chr_order[n] = 0xFFFF;              \
        g_state.chr_id[n] = 0xFFFF;                 \
    }                                               \
    g_chr_pal_slot[0] = g_chr_pal_slot[1] = 0xFFFFFFFF;

CTX(1, 5, show_back)

// FUNCTION 0x407110
void trans_in_11(void)
{
    pal_apply();
    buffer_copy(g_front_buffer, g_back_buffer);
    present_all(NULL);
}

// FUNCTION 0x407A60
void trans_in_31(void)
{
    pal_black();
    buffer_copy(g_front_buffer, g_back_buffer);
    present_all(NULL);
    pump_messages();
    pal_fade_in(4);
}
