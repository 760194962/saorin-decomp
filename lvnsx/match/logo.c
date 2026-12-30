/* Leaf logo, opening movie, start menu */
#include "match3.h"

typedef struct {
    WORD x, y, w, h;
} NameHdr;

extern PALETTEENTRY g_pal_cur[];
extern BYTE g_start_enable[];
extern DWORD g_op_credit_mask[16][4];
extern BYTE g_save_slot;
extern HWND g_hwnd;
extern BYTE g_disp_state;
extern HGLOBAL g_event_data;
#include "state.h"
extern DWORD g_op_clock;
extern WORD g_logo_deltas[5][3];
extern int g_op_flare_vel[3][2];
extern HGLOBAL g_op_name_buf;
extern WORD g_force_fade;
extern WORD g_weather_erase;
extern WORD g_script_stop;
extern BYTE g_prev_empty;
extern int g_op_credit_step;
extern BYTE * g_start_items[];
extern int g_op_flare_wh[3][2];
extern DWORD g_op_t2_title;
extern HGLOBAL g_op_flares[3];
extern WORD g_game_mode;
extern WORD g_pal_steps;
extern WORD g_in_transition;
extern NameHdr g_op_name_hdr;
extern WORD g_bpp;
extern WORD g_can_skip;
extern WORD g_weather_draw_only;
extern int g_op_flare_whitened;

#define MSG_X (*(WORD *)&g_state.vars[212])
#define MSG_Y (*(WORD *)&g_state.vars[214])
#define DIB_PIXELS 0x428

HGLOBAL mem_alloc(DWORD size, char *tag);
HGLOBAL pak_load(char *name, DWORD *size, int which);
DWORD   tick(void);
void    wait_ticks(short n);
void    wait_since(DWORD t0, short n);
void    input_clear(void);
void    handle_free(HGLOBAL *h);
void    lfg_decode_handle(HGLOBAL buf, HGLOBAL img, short x, short y);
void    blit_back_to_front(RECT *r);
void    buf_fill_rect(HGLOBAL h, short x0, short y0, short x1, short y1, WORD c);
void    buf_copy(HGLOBAL dst, HGLOBAL src);
void    buf_clear_show(HGLOBAL h);
void    fill_buffer(HGLOBAL h);
void    pal_copy_all(PALETTEENTRY *dst, PALETTEENTRY *src);
void    pal_set_black(void);
void    pal_restore(void);
void    pal_dim(void);
void    pal_whiten(short a, short b);
void    pal_fade_to_white(short units);
void    pal_fade_from_white(short units);
void    pal_fade_to_black(short units);
void    pal_fade_from_black(short units);
void    pal_fade_dim_to_black(int units);
void    cd_play(BYTE track, int loop);
void    cd_fade_out(void);
void    weather_set(BYTE mode);
void    weather_redraw(void);
void    weather_stop(void);
void    opening_flares(int row);
void    opening_credit(int row);
void    title_logo(void);
void    trans_in(short n);
void    trans_out(short n);
void    trans_in_fade(void);
void    trans_out_fade(void);
void    show_back(void);
void    bg_load(BYTE id);
void    name_entry(void);
void    game_load(int which);
void    script_load(WORD n, int keep);
void    script_run(void);
short   save_slot_menu(int saving);
short   save_read_slot(WORD slot);
void    save_inherit_flags(void);
void    sys_load_merge(void);
short   menu_run(BYTE **items, WORD n, BYTE *en, int def, int a, int b, int c);

CTX(13, 1, leaf_logo_cycle)

// FUNCTION 0x40B590
void leaf_logo_cycle(PALETTEENTRY *p, short step)
{
    int n;

    if (step < 0) {
        p->peRed = p->peGreen = p->peBlue = 255;
        return;
    }
    n = (short)(step / 5);
    if (n < 5) {
        p->peRed += g_logo_deltas[n][0];
        p->peGreen += g_logo_deltas[n][1];
        p->peBlue += g_logo_deltas[n][2];
    }
}

CTX(6, 5, leaf_logo)

