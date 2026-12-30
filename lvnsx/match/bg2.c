#include "match3.h"
extern WORD g_game_mode;
extern BYTE g_date_shown;
extern RECT g_blit_rect;
extern HGLOBAL g_scn_text;
extern HGLOBAL g_event_data;
extern char g_bg_time_suffix[];
extern short g_menu_height;
extern PALETTEENTRY g_pal_prev[];
extern WORD g_fb_width;
extern WORD g_can_skip;
extern WORD g_fb_height;
extern HGLOBAL g_bg_buf;
#include "state.h"
extern WORD g_window_mode;
extern int g_cd_state;
extern PALETTEENTRY g_pal_bg[];
extern PALETTEENTRY g_pal_base[];
extern PALETTEENTRY g_pal_cur[];
extern volatile WORD g_client_h;
extern DWORD g_chr_pal_slot[2];
extern volatile WORD g_client_w;
extern HWND g_hwnd;

int     str_format(char *buf, char *fmt, ...);
void    game_exit(char *msg);
HGLOBAL pak_load(char *name, DWORD *size, int which);
HGLOBAL mem_alloc(DWORD size, char *tag);
int     mem_free(HGLOBAL h);
void    handle_free(HGLOBAL *h);
void    pal_copy_all(PALETTEENTRY *dst, PALETTEENTRY *src);
void    pal_copy_range(PALETTEENTRY *dst, PALETTEENTRY *src, int first, int count);
void    pal_apply_filter(BYTE kind, int fade);
void    pal_set_entry(PALETTEENTRY *p, BYTE r, BYTE g, BYTE b);
void    pal_fade_to_white(short units);
void    pal_fade_from_white(short units);
void    blood_slash(int mode);
void    fill_buffer(HGLOBAL h);
void    buf_fill_rect(HGLOBAL h, int x0, int y0, int x1, int y1, short colour);
int     lf2_draw(HGLOBAL dib, HGLOBAL lf2, short x, short y, int base);
void    weather_set_palette(BYTE bg, PALETTEENTRY *pal);
void    weather_set(BYTE mode);
void    weather_stop(void);
void    show_back(void);
void    wait_ticks(short n);
void    chr_pal_gc(void);
void    chr_pal_lock(int mode);
void    screen_fill(WORD colour);
void    bg_backup(HGLOBAL dst, HGLOBAL src);
void    bg_restore(HGLOBAL dst, HGLOBAL src);
void    bg_restore_col(HGLOBAL dst, HGLOBAL src, short x);
HGLOBAL lzss_decode_alloc(BYTE *src, char *tag);
void    cd_fade_out(void);

#define DIB_PIXELS 0x428

// FUNCTION 0x40C540
short sjis_strlen(BYTE *s)
{
    short n;
    BYTE  c;

    n = 0;
    while ((c = *s++) != 0) {
        if (c < 0x80) {
            n++;
        } else {
            n += 2;
            s++;
        }
    }
    return n;
}

CTX(5, 1, bg_load)

