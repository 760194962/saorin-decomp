/* The menu every choice goes through */
#include "match.h"
#include "state.h"

#define MSG_X g_state.menu_x
#define MSG_Y g_state.menu_y
#define SCALE_X(v) ((v) * g_window_w / g_view_w)
#define SCALE_Y(v) ((v) * g_window_h / g_view_h)

/* Shows the n entries (each may start with B9 xx = column, BA lo hi = line) and returns the one clicked, or -1.
 * enable[i] 0 = grey and not selectable; cancel = right button leaves; game = right button opens the game's menu;
 * jump = move the pointer to the default entry */

void  present_all(RECT *r);
extern volatile WORD g_window_w, g_window_h;
void  mouse_move(WORD x, WORD y);
void  input_clear(void);
void  rect_union(RECT *dst, RECT *src);
extern WORD g_input_flags;
void  msg_redraw(BYTE *msg);
void  rect_copy(RECT *dst, RECT *src);
extern BYTE g_pal_shown;
extern WORD g_mouse_x, g_mouse_y, g_auto_cursor, g_mode, g_msg_end, g_view_w, g_view_h;
void  pal_dim_in(int speed);
BYTE *script_run(short x, short y, BYTE *p, WORD col, WORD shadow, int type, int scenario);
void  wait_ticks(short n);
void  rect_set(RECT *r, int x0, int y0, int x1, int y1);
void  rclick_menu(void);

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8,p_9,p_10,p_11,p_12,p_13,p_14,p_15;
// FUNCTION 0x401F20
short menu_run(BYTE **items, short n, BYTE *enable, short def, short cancel, short game, short jump)
{
    extern int q_1;
    short pos[12][2];
    WORD color;
    extern int q_3,q_2;
    short cur;
    extern int q_5,q_4;
    WORD ty;
    extern int q_10,q_9,q_8,q_7,q_6;
    BYTE *p;
    extern int q_15,q_14,q_13,q_12,q_11;
    WORD x;
    extern int q_17,q_16;
    short y;
    extern int q_22,q_21,q_20,q_19,q_18;
    RECT rc[12];
    WORD mx;
    WORD tx;
    extern int q_24,q_23;
    WORD my;
    extern int q_25;
    short i;
    extern int q_28,q_27,q_26;
    char first;

    first = 1;
    if (n > 12)
        n = 12;
    cur = def;
    for (;;) {
        if (first) {
            for (i = 0; i < n; i++) {
                rect_set(&g_dirty_rect, 640, 400, 0, 0);
                if (enable[i])
                    color = cur == i ? 15 : 4;
                else
                    color = 4;
                p = items[i];
                for (;;) {
                    if (*p == 0xB9) {
                        p++;
                        MSG_X = *p * 8;
                        p++;
                    } else if (*p == 0xBA) {
                        p++;
                        MSG_Y = *p;
                        p++;
                        MSG_Y += (*p << 8);
                        p++;
                    } else
                        break;
                }
                pos[i][0] = MSG_X;
                pos[i][1] = MSG_Y;
                script_run(MSG_X, MSG_Y, p, color, 0, 0, 0);
                rect_copy(&rc[i], &g_dirty_rect);
                MSG_Y += 4;
            }
            first = 0;
            for (i = 0; i < n; i++)
                rect_union(&g_dirty_rect, &rc[i]);
            present_all(&g_dirty_rect);
            if (g_auto_cursor && jump) {
                WORD cx, cy;
                short k;

                mx = g_mouse_x;
                my = g_mouse_y;
                if (cur == -1) {
                    tx = rc[0].left - 16;
                    ty = (rc[0].bottom + rc[0].top) / 2;
                } else {
                    tx = 8 + rc[cur].left;
                    ty = (rc[cur].top + rc[cur].bottom) / 2;
                }
                for (k = 0; 16 > k; k++) {
                    if (mx != g_mouse_x || g_mouse_y != my)
                        break;
                    cx = tx * g_window_w / g_view_w;
                    cy = ty * g_window_h / g_view_h;
                    if (abs(g_mouse_x - cx) <= 1 && abs(g_mouse_y - cy) <= 1)
                        break;
                    mx = (g_mouse_x + cx) / 2;
                    my = (g_mouse_y + cy) / 2;
                    mouse_move(mx, my);
                    wait_ticks(1);
                }
                if (k >= 16) {
                    mx = tx * g_window_w / g_view_w;
                    my = ty * g_window_h / g_view_h;
                    mouse_move(mx, my);
                }
            }
            if (0 == g_pal_shown)
                pal_dim_in(1);
        }
        if (cur != def) {
            rect_set(&g_dirty_rect, 640, 400, 0, 0);
            if (0 <= def) {
                script_run(pos[def][0], pos[def][1], items[def], 4, 0, 0, 0);
            }
            if (cur >= 0) {
                color = enable[cur] ? 15 : 4;
                script_run(pos[cur][0], pos[cur][1], items[cur], color, 0, 0, 0);
            }
            present_all(&g_dirty_rect);
        }
        def = cur;
        cur = -1;
        for (i = 0; i < n; i++) {
            if (SCALE_X(rc[i].left) <= g_mouse_x && SCALE_X(rc[i].right) >= g_mouse_x && SCALE_Y(rc[i].top) <= g_mouse_y && SCALE_Y(rc[i].bottom) >= g_mouse_y) {
                cur = i;
                break;
            }
        }
        if (g_input_flags & 9) {
            if (cur == -1)
                cur = n - 1;
            else {
                cur += n - 1;
                if (cur >= n)
                    cur = cur - n;
            }
            x = SCALE_X((WORD)(8 + rc[cur].left));
            y = SCALE_Y((WORD)((rc[cur].bottom + rc[cur].top) / 2));
            mouse_move(x, y);
        } else if (6 & g_input_flags) {
            if (cur == -1)
                cur = 0;
            else {
                cur++;
                if (cur >= n)
                    cur -= n;
            }
            x = SCALE_X((WORD)(rc[cur].left + 8));
            y = SCALE_Y((WORD)((rc[cur].bottom + rc[cur].top) / 2));
            mouse_move(x, y);
        }
        if (g_input_flags & 0x10) {
            input_clear();
            if (game && g_mode == 4) {
                rclick_menu();
                if (g_msg_end) {
                    cur = -1;
                    break;
                }
                msg_redraw(items[0]);
                MSG_Y += 12;
                present_all(&g_dirty_rect);
                first = 1;
            }
            if (cancel) {
                cur = -1;
                break;
            }
        } else if (g_input_flags & 0x20) {
            input_clear();
            if (cur != -1 && enable[cur]) {
                script_run(pos[cur][0], pos[cur][1], items[cur], 15, 0, 0, 0);
                present_all(&g_dirty_rect);
                break;
            }
        }
        pump_messages();
    }
    return cur;
}
