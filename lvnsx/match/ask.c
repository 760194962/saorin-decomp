/* Yes/no question, hex digits, message commands, BGM test line */
#include "match.h"
#include "state.h"

extern BYTE    g_text_yesno[], g_yesno_items[], g_yesno_flags[];
extern WORD    g_msg_end;
extern HGLOBAL g_knj;
extern BYTE    g_bgm_line[];
extern BYTE   *g_bgm_title[], *g_maker_name[];
extern short   g_bgm_maker[];

void  buffer_copy(HGLOBAL d, HGLOBAL s);
void  present_all(RECT *r);
void  rect_set(RECT *r, int x0, int y0, int x1, int y1);
void  rect_copy_buffer(HGLOBAL d, HGLOBAL s, RECT *r);
int   menu_run(BYTE *items, int n, BYTE *flags, int def, int a, int b, int c);
BYTE *script_run(short x, short y, BYTE *text, int col, int a, int b, int c);
void  log_add(BYTE msg);
void *mem_wire(HGLOBAL h);
void  mem_unwire(HGLOBAL h);
void  text_show_a(WORD n);
void  text_show_b(WORD n);
void  text_show_c(WORD n);
void  opening(void);
void  opening2(void);

// FUNCTION 0x40ED90
BYTE ask_yesno(BYTE *text)
{
    short r;

    buffer_copy(g_front_buffer, g_back_buffer);
    present_all(0);
    g_state.menu_x = 224;
    g_state.menu_y = 128;
    script_run(224, 128, text, 15, 0, 0, 0);
    script_run(g_state.menu_x, g_state.menu_y, g_text_yesno, 15, 0, 0, 0);
    present_all(&g_dirty_rect);
    g_state.menu_x = 272;
    g_state.menu_y += 8;
    r = menu_run(g_yesno_items, 2, g_yesno_flags, 1, 1, 0, 1);
    buffer_copy(g_front_buffer, g_back_buffer);
    present_all(0);
    return r == 0;
}

