#include "match.h"
#include "state.h"

extern BYTE    g_ov_delay, g_ov_speed, g_msg_overlay_active;
extern WORD    g_cursor_on, g_cursor_wait, g_cursor_glyph, g_cursor_x, g_cursor_y;
extern WORD    g_skip, g_skip_on, g_can_skip, g_input_flags, g_bpp;
extern WORD    g_ov_offset, g_ov_wrapped, g_ov_margin_x, g_ov_start_y, g_ov_col, g_ov_shadow;
extern HGLOBAL g_scn_text;

void *mem_lock_once(HGLOBAL h);
void  cursor_blink(void);
void  input_clear(void);
void  glyph_draw(short x0, short y0, short no, short col, short shadow);

/* The next character (or more when hurried) of the text written over a swaying picture; see msg_overlay_init.
 * flags[117..119] and [120..122] are set by the C8 and CC commands. */
// FUNCTION 0x4093C0
void msg_overlay_step(void)
{
    WORD fast;
    WORD w;
    WORD n;
    BYTE *p;
    WORD c;
    WORD stop;

    stop = 0;
    if (g_ov_delay) {
        g_ov_delay--;
        return;
    }
    if (g_cursor_on) {
        if (g_skip)
            g_input_flags |= 0x20;
        cursor_blink();
        return;
    }
    p = (BYTE *)mem_lock_once(g_scn_text) + g_ov_offset;
    n = 0;
    fast = 0;
    while (1) {
        if (g_input_flags & 0x20) {
            fast = 1;
            g_input_flags &= ~0x20;
        }
        c = *p++;
        if (c == 0xAF) {
            g_msg_overlay_active = 0;
        } else if (c >= 0x20) {
            switch ((BYTE)c) {
            case 0xB0:
                if (!g_ov_wrapped) {
                    g_cursor_y += 30;
                    g_cursor_x = g_ov_margin_x;
                }
                break;
            case 0xB1:
                g_cursor_x = 0;
                if (!g_ov_wrapped)
                    g_cursor_y += 30;
                break;
            case 0xB2:
                fast = 0;
                if (!g_skip && !(g_skip_on && g_can_skip)) {
                    g_cursor_wait = 4;
                    g_cursor_glyph = 223;
                    g_cursor_on = 1;
                    input_clear();
                    stop = 1;
                }
                break;
            case 0xB3:
                fast = 0;
                if (!g_skip) {
                    g_cursor_wait = 4;
                    g_cursor_glyph = 226;
                    g_cursor_on = 1;
                    input_clear();
                    stop = 1;
                }
                break;
            case 0xB4:
                g_ov_col = *p;
                p++;
                break;
            case 0xB5:
                g_ov_shadow = *p;
                p++;
                break;
            case 0xB6:
                g_ov_speed = *p;
                p++;
                break;
            case 0xB9:
            case 0xBA:
                w = *p;
                p++;
                if (c == 0xB9) {
                    g_ov_margin_x = g_cursor_x = w << 3;
                } else {
                    w += (WORD)(*p << 8);
                    p++;
                    g_ov_start_y = g_cursor_y = w;
                }
                break;
            case 0xC8:
                g_state.flags[117] = 1;
                g_state.flags[118] = *p;
                p++;
                g_state.flags[119] = *p;
                p++;
                break;
            case 0xCC:
                g_state.flags[120] = 1;
                g_state.flags[121] = *p;
                p++;
                g_state.flags[122] = *p;
                p++;
                break;
            }
        } else {
            c = (c << 8) + *p++;
            g_ov_wrapped = 0;
            if (g_cursor_x >= 592) {
                g_cursor_y += 30;
                g_ov_wrapped = 1;
                g_cursor_x = g_ov_margin_x;
            }
            if (c) {
                if (c == 0xFFFF)
                    c = 0;
                glyph_draw(g_cursor_x, g_cursor_y, c, 8, 4);
                g_ov_delay = g_ov_speed;
            }
            g_cursor_x += 24;
        }
        if (!g_msg_overlay_active || stop == 1)
            break;
        if (g_bpp <= 8) {
            if (!fast && !g_skip && !(g_skip_on && g_can_skip))
                break;
        } else {
            if (n >= 3 && !fast && !g_skip && !(g_skip_on && g_can_skip))
                break;
        }
        n++;
    }
    g_ov_offset = p - (BYTE *)mem_lock_once(g_scn_text);
}
