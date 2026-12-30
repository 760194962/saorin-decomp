/* Redraws text already read */
#include "match.h"
#include "state.h"

extern State   g_kept;
extern HGLOBAL g_scn_text;

void glyph_draw(short x0, short y0, short no, short col, short shadow);

/* Draws the message on screen again, from its start (kept in g_kept) up to `end`, without the waits and the
 * pictures: the commands in between are only stepped over */
// FUNCTION 0x403FB0
void msg_redraw(BYTE *end)
{
    BYTE *p;
    WORD c, draw, wrapped, hang, w;
    int  i;

    p = (BYTE *)mem_lock(g_scn_text) + g_kept.text_off;
    mem_unlock(g_scn_text);
    g_state.text_off = g_kept.text_off;
    g_state.menu_x = g_kept.menu_x;
    g_state.menu_y = g_kept.menu_y;
    g_state.col = g_kept.col;
    g_state.shadow = g_kept.shadow;
    while (p != end) {
        c = *p++;
        if (c == 0xAF)
            break;
        if (c >= 0x20) {
            switch ((BYTE)c) {
            case 0x30:
            case 0x31:
            case 0x33:
            case 0x34:
            case 0x35:
            case 0x36:
            case 0x3A:
            case 0x3B:
            case 0x3C:
                p++;
                break;
            case 0x37:
                p += 2;
                break;
            case 0x38:
                p += 2;
                break;
            case 0x39:
                p++;
                break;
            case 0x4B:
            case 0x4C:
                p += 2;
                break;
            case 0x61:
                i = 0;
                break;
            case 0x62:
            case 0x63:
            case 0x67:
            case 0x68:
            case 0x6B:
            case 0x6C:
                p++;
                break;
            case 0x65:
                i = 0;
                break;
            case 0x6A:
                i = 0;
                break;
            case 0x80:
            case 0x83:
            case 0x84:
            case 0x87:
                p++;
                break;
            case 0x82:
                i = 0;
                break;
            case 0x86:
                i = 0;
                break;
            case 0xA0:
            case 0xA4:
            case 0xA5:
                p++;
                break;
            case 0xA2:
                p += 2;
                break;
            case 0xB0:
                if (!wrapped) {
                    g_state.menu_x = g_kept.menu_x;
                    g_state.menu_y += 30;
                }
                break;
            case 0xB1:
                g_state.menu_x = 0;
                if (!wrapped)
                    g_state.menu_y += 30;
                break;
            case 0xB3:
                i = 0;
                break;
            case 0xB4:
                g_state.col = *p;
                p++;
                break;
            case 0xB5:
                g_state.shadow = *p;
                p++;
                break;
            case 0xB6:
                p++;
                break;
            case 0xB7:
                p++;
                break;
            case 0xB9:
            case 0xBA:
                w = *p;
                p++;
                if (c == 0xB9) {
                    g_kept.menu_x = g_state.menu_x = w << 3;
                } else {
                    w += (WORD)(*p << 8);
                    p++;
                    g_kept.menu_y = g_state.menu_y = w;
                }
                break;
            case 0xBC:
                i = 0;
                break;
            case 0xBD:
            case 0xBE:
            case 0xBF:
            case 0xC0:
                p += 3;
                break;
            case 0xC1:
            case 0xC2:
            case 0xC3:
                p += 2;
                break;
            case 0xC4:
                p += 5;
                break;
            case 0xC5:
            case 0xC6:
                p += 6;
                break;
            case 0xC8:
            case 0xCC:
                p += 2;
                break;
            case 0xCA:
                i = 0;
                break;
            }
        } else {
            c = (c << 8) + *p++;
            wrapped = 0;
            if (g_state.menu_x >= 592) {
                g_state.menu_x = g_kept.menu_x;
                wrapped = 1;
                g_state.menu_y += 30;
            }
            if (c) {
                if (c == 0x1FFF)
                    c = 0;
                glyph_draw(g_state.menu_x, g_state.menu_y, c, g_state.col, g_state.shadow);
            }
            g_state.menu_x += 24;
        }
    }
    InvalidateRect(g_hwnd, NULL, FALSE);
}
