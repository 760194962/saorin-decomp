#include "match.h"
#include "state.h"

extern BYTE   g_save_valid, g_rclick_flags[];
extern BYTE  *g_rclick_items[];
extern BYTE   g_ask_back[], g_ask_title[];
extern WORD   g_msg_end;

void  buffer_copy(HGLOBAL d, HGLOBAL s);
void  present_all(RECT *r);
short menu_run(BYTE **items, short n, BYTE *flags, short def, WORD a, WORD b, WORD c);
void  pal_undim(void), wait_confirm(void), pal_dim(void), log_view(void);
BYTE  ask_yesno(BYTE *text);
void  cd_stop(void), se_stop(void), se_free(void);
void  state_return(int which);
void  trans_out(BYTE n);

/* The menu on the right mouse button while a story runs: hide the text, read back, return to the last choice, give up */
// FUNCTION 0x401DB0
void rclick_menu(void)
{
    short cur, again;

    g_rclick_flags[2] = g_save_valid ? 1 : 0;
    buffer_copy(g_front_buffer, g_back_buffer);
    present_all(0);
    cur = 0;
    again = 1;
    while (again) {
        g_state.menu_x = 224;
        g_state.menu_y = 100;
        cur = menu_run(g_rclick_items, 4, g_rclick_flags, cur, 1, 0, 1);
        if (cur == -1) {
            buffer_copy(g_front_buffer, g_back_buffer);
            present_all(0);
            break;
        }
        switch (cur) {
        case 0:
            buffer_copy(g_front_buffer, g_back_buffer);
            present_all(0);
            pal_undim();
            wait_confirm();
            pal_dim();
            again = 0;
            break;
        case 1:
            log_view();
            break;
        case 2:
            if (ask_yesno(g_ask_back)) {
                again = 0;
                cd_stop();
                se_stop();
                se_free();
                state_return(1);
                g_msg_end = 2;
            }
            break;
        case 3:
            if (ask_yesno(g_ask_title)) {
                trans_out(6);
                g_msg_end = 1;
                again = 0;
            }
            break;
        }
    }
    g_state.menu_x = 16;
    g_state.menu_y = 10;
}
