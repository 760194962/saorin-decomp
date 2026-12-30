/* Redraws text already read, for the message log */
#include "match.h"

/* Draws the text at p, up to its end, starting at (left, top): for the pages of the message log */

void glyph_draw(short x0, short y0, short no, short col, short shadow);

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8;
// FUNCTION 0x404350
void text_redraw(WORD left, WORD top, BYTE *p, WORD col, WORD shadow)
{
    extern int q_1;
    WORD hang;
    WORD c;
    extern int q_2;
    WORD wrapped;
    WORD draw;
    extern int q_4,q_3;
    WORD w;
    extern int q_6,q_5;
    WORD x;
    int i;
    extern int q_8,q_7;
    WORD y;

    x = left;
    y = top;
    while ((c = *p++) != 0xAF) {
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
                    x = left;
                    y += 30;
                }
                break;
            case 0xB1:
                x = 0;
                if (!wrapped)
                    y += 30;
                break;
            case 0xB3:
                i = 0;
                break;
            case 0xB4:
                col = *p;
                p++;
                break;
            case 0xB5:
                shadow = *p;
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
                    x = w << 3;
                } else {
                    w += (WORD)(*p << 8);
                    p++;
                    y = w;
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
            if (x >= 592) {
                x = left;
                y += 30;
                wrapped = 1;
            }
            if (c) {
                if (c == 0x1FFF)
                    c = 0;
                glyph_draw(x, y, c, col, shadow);
            }
            x += 24;
        }
    }
    InvalidateRect(g_hwnd, NULL, FALSE);
}
