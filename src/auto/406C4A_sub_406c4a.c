#include <windows.h>

// SYMBOL 0x406A19 sub_406a19
// SYMBOL 0x43C5B8 g_font_selected
// SYMBOL 0x43C5BC g_font_old
// SYMBOL 0x45A710 g_text_dc
// SYMBOL 0x45ABA4 g_45aba4

int sub_406a19();
extern int g_font_selected;
extern int g_font_old;
extern int g_text_dc;
extern int g_45aba4;

// FUNCTION 0x406C4A
int sub_406c4a(int a1, int a2, int a3, int a4)
{
    int p;
    int a;

    if (!sub_406a19()) {
        return 1;
    }
    a = CreateFontA(a2, a3, 0, 0, a4, 0, 0, 0, 1, 0, 0, 0, 0, a1);
    if (!g_font_selected) {
        g_font_old = SelectObject(g_text_dc, a);
        g_font_selected = 1;
    } else {
        p = SelectObject(g_text_dc, a);
        DeleteObject(p);
    }
    g_45aba4 = a2;
    return 0;
}
