#include <windows.h>

// SYMBOL 0x4201AC str_copy
// SYMBOL 0x43C5C0 g_font_name
// SYMBOL 0x43C5E0 g_font_changed
// SYMBOL 0x43C5B8 g_font_selected
// SYMBOL 0x43C5BC g_font_old
// SYMBOL 0x45A710 g_text_dc

extern char    g_font_name[32];
extern int     g_font_changed, g_font_selected;
extern HGDIOBJ g_font_old;
extern HDC     g_text_dc;

void str_copy(char *dst, char *src);

// FUNCTION 0x406750
void font_set_name(char *name)
{
    str_copy(g_font_name, name);
    g_font_changed = 1;
}

// FUNCTION 0x406776
void font_get_name(char *name)
{
    str_copy(name, g_font_name);
}

// FUNCTION 0x406CF9
void font_release(void)
{
    HGDIOBJ f;

    if (g_font_selected == 1) {
        f = SelectObject(g_text_dc, g_font_old);
        DeleteObject(f);
        g_font_selected = 0;
    }
}
