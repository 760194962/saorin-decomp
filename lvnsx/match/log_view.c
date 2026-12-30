/* Redraws text already read: the current message, and the message log */
#include "match.h"
#include "state.h"

extern State   g_kept;
extern HGLOBAL g_scn_text, g_view_text;
extern BYTE    g_view_no;
extern WORD    g_window_h, g_mouse_x, g_mouse_y, g_input_flags;
void  glyph_draw(short x, short y, short no, WORD col, WORD shadow);
void  text_redraw(WORD left, WORD y, BYTE *p, WORD col, WORD shadow);
void  trans_cut(void);
void  view_load(BYTE no);
void *mem_wire(HGLOBAL h);
void  mem_unwire(HGLOBAL h);
int   mem_free(HGLOBAL h);
void  present_all(RECT *r);
void  wait_ticks(short n);
void  mouse_move(WORD x, WORD y);
void  input_clear(void);

extern int p_0,p_1,p_2,p_3;
// FUNCTION 0x410920
void log_view(void)
{
    extern int q_1;
    BYTE drawn;
    extern int q_6,q_5,q_4,q_3,q_2;
    WORD n;
    WORD c;
    extern int q_7;
    WORD last;
    extern int q_12,q_11,q_10,q_9,q_8;
    BYTE *p;
    BYTE lower;

    trans_cut();
    if (g_state.log_count >= 2) {
        n = g_state.log_count - 2;
        lower = 0;
        g_view_text = 0;
        last = 0xFFFF;
        g_view_no = 0xFF;
        drawn = 1;
        while (1) {
            if (n != last) {
                trans_cut();
                view_load(g_state.log[n].scn);
                p = mem_wire(g_view_text);
                p += ((WORD *)p)[g_state.log[n].msg + 1];
                text_redraw(16, 10, p, 15, 0);
                last = n;
                drawn = 0xFF;
            }
            if (drawn != lower) {
                c = lower ? 4 : 15;
                if (n == 0)
                    c = 0;
                glyph_draw(608, 4, 0xE0, c, 0);
                c = lower ? 15 : 4;
                if (g_state.log_count - 2 <= n)
                    c = 0;
                glyph_draw(608, 372, 0xE1, c, 0);
                drawn = lower;
                present_all(&g_dirty_rect);
            }
            wait_ticks(2);
            lower = g_mouse_y < g_window_h / 2 ? 0 : 1;
            if (g_input_flags & 0x50)
                break;
            if (g_input_flags & 1) {
                if (n) {
                    mouse_move(620, 16);
                    lower = 0;
                    g_input_flags |= 0x20;
                }
                g_input_flags &= ~1;
            } else if (g_input_flags & 4) {
                if (g_state.log_count - 2 > n) {
                    mouse_move(620, 384);
                    lower = 1;
                    g_input_flags |= 0x20;
                }
                g_input_flags &= ~4;
            }
            if (g_input_flags & 0x20) {
                if (!lower) {
                    if (n)
                        n--;
                } else {
                    if (g_state.log_count - 2 > n)
                        n++;
                }
                input_clear();
            }
            pump_messages();
        }
        if (g_view_text) {
            mem_unwire(g_view_text);
            mem_free(g_view_text);
            g_view_text = 0;
        }
        trans_cut();
    }
}
