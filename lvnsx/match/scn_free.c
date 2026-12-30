#include "match.h"
#include "state.h"

extern char *g_title_items[], g_title_flags[];
extern char *g_save_cur, *g_save_a, *g_save_b;
extern BYTE  g_save_valid;
extern HGLOBAL g_scn_event, g_scn_text, g_font, g_bg_image[1];
extern WORD  g_input_flags;
int  menu_run(char *flags, int n, char **items, int def, int a, int b);
void fade_out(int speed);
void screen_clear_front(HGLOBAL h);
void buffer_clear(HGLOBAL h);
void trans_a(void);
void trans_b(void);
void buffer_copy(HGLOBAL d, HGLOBAL s);
void present_all(int now);
void pal_black(void);
void pal_fade_in(int n);
void rect_fill(HGLOBAL h, int x0, int y0, int x1, int y1, short col);

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8,p_9,p_10;
// FUNCTION 0x401D80
void scn_free(BYTE no)
{
    if (g_state.scn_no != no) {
        handle_free(&g_scn_event);
        handle_free(&g_scn_text);
        g_state.scn_no = 0xFF;
    }
}
