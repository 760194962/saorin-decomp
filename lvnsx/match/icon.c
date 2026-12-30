/* The blinking page icon at the end of a message */
#include "match.h"

extern WORD g_skip_on, g_can_skip, g_mode, g_input_flags;

HGLOBAL mem_alloc(DWORD size, char *tag);
void    rect_grab(HGLOBAL d, HGLOBAL s, short x, short y, short w, short h);
void    rect_put(HGLOBAL d, HGLOBAL s, short x, short y, short w, short h);
void    glyph_draw(short x, short y, short no, WORD col, WORD shadow);
void    present_all(RECT *r);
void    wait_ticks(short n);
void    input_clear(void);
void    pal_undim(void), pal_dim(void), wait_confirm(void);
void    rclick_menu(void);

// FUNCTION 0x404630
int wait_icon(WORD x, WORD y, short glyph, WORD col, WORD shadow, int allow)
{
    HGLOBAL buf[2]; HGLOBAL h; WORD blink; short timer; int ret;

    ret = 0;
    if (g_skip == 1)
        return 0;
    if (g_skip_on == 1 && g_can_skip == 1 && glyph != 0xE2)
        return 0;
    buf[0] = mem_alloc(26 * 26, "cursor buf 1");
    buf[1] = mem_alloc(26 * 26, "cursor buf 2");
    rect_grab(buf[0], g_front_buffer, x, y, 26, 26);
    glyph_draw(x, y, glyph, col, shadow);
    present_all(&g_dirty_rect);
    rect_grab(buf[1], g_front_buffer, x, y, 26, 26);
    timer = 0;
    blink = 0;
    input_clear();
    while (g_skip != 1) {
        wait_ticks(3);
        if ((blink & 3) == 3) {
            rect_put(g_front_buffer, buf[blink / 4], x, y, 26, 26);
            present_all(&g_dirty_rect);
        }
        if (g_mode == 8) {
            g_input_flags = 0;
            if (timer >= (glyph == 0xE2 ? 36 : 24))
                g_input_flags = 0x20;
        }
        if (g_input_flags & 0x20)
            break;
        if (g_input_flags & 0x10) {
            if (allow && g_mode == 4) {
                rclick_menu();
                ret = 1;
            }
            break;
        }
        if (g_input_flags & 0x40) {
            h = g_front_buffer;
            g_front_buffer = g_back_buffer;
            g_back_buffer = h;
            present_all(0);
            pal_undim();
            wait_confirm();
            pal_dim();
            h = g_front_buffer;
            g_front_buffer = g_back_buffer;
            g_back_buffer = h;
            present_all(0);
            g_input_flags &= ~0x40;
        }
        blink++;
        pump_messages();
        blink &= 7;
        timer++;
    }
    if (!ret) {
        rect_put(g_front_buffer, buf[0], x, y, 26, 26);
        present_all(&g_dirty_rect);
    }
    handle_free(&buf[0]);
    handle_free(&buf[1]);
    input_clear();
    return ret;
}
