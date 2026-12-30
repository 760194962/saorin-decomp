/* Text glyphs, the "click to go on" icon and the message overlay */
#include "match3.h"

extern WORD g_cursor_y;
extern WORD g_fb_width;
extern BYTE g_ov_speed;
extern BYTE *g_front_index;
extern WORD g_ov_offset;
extern BYTE g_msg_overlay_active;
extern WORD g_cursor_glyph;
#include "state.h"
extern WORD g_ov_shadow;
extern WORD g_auto_skip;
extern BYTE *g_front_pixels;
extern BYTE g_ov_kinsoku[37][2];
extern WORD g_can_skip;
extern WORD g_ov_col;
extern HGLOBAL g_font;
extern WORD g_cursor_wait;
extern WORD g_fb_height;
extern WORD g_game_mode;
extern WORD g_ov_start_y;
extern WORD g_cursor_shown;
extern BYTE g_ov_delay;
extern WORD g_cursor_x;
extern WORD g_cursor_on;
extern BYTE *g_front_bmi;
extern WORD g_ov_wrapped;
extern WORD g_ov_margin_x;
extern HGLOBAL g_scn_text;
extern WORD g_bpp;

extern void (*g_overlay_step)(void);

void   *mem_lock_once(HGLOBAL h);
HGLOBAL mem_alloc(DWORD size, char *tag);
void    handle_free(HGLOBAL *h);
void    rect_expand(RECT *r, int x0, int y0, int x1, int y1);
void    input_clear(void);
void    buf_grab_rect(HGLOBAL dst, HGLOBAL src, WORD x, WORD y, WORD w, WORD h);
void    buf_put_rect(HGLOBAL dst, HGLOBAL src, WORD x, WORD y, WORD w, WORD h);
void    buf_copy(HGLOBAL dst, HGLOBAL src);
void    blit_back_to_front(RECT *r);
void    rclick_menu(void);
void    pal_undim(void);
void    pal_dim(void);
void    wait_confirm(void);
void    chr_pal_lock(int lock);
void    text_draw_glyph(short x, short y, short g, short fg, short shadow);
void    msg_overlay_step(void);
void    msg_overlay_wait_icon(void);

#define LOCK_FRONT() \
    g_front_bmi = (BYTE *)mem_lock(g_front_buffer); \
    g_front_index = g_front_bmi + 0x28; \
    g_front_pixels = g_front_index + 0x400;

CTX(5, 8, wait_icon_draw)

// FUNCTION 0x409320
void msg_overlay_init(WORD x, WORD y, BYTE *src, WORD col, WORD shadow)
{
    g_ov_offset = src - (BYTE *)mem_lock_once(g_scn_text);
    g_ov_margin_x = g_cursor_x = x;
    g_ov_start_y = g_cursor_y = y;
    g_ov_col = col;
    g_ov_shadow = shadow;
    g_ov_speed = 0;
    g_ov_delay = 0;
    g_ov_wrapped = 0;
    g_cursor_on = 0;
    g_cursor_glyph = 0;
    g_cursor_shown = 0;
    g_cursor_wait = 0;
    g_overlay_step = msg_overlay_step;
    g_msg_overlay_active = 1;
    input_clear();
}

CTX(5, 6, msg_overlay_step)

