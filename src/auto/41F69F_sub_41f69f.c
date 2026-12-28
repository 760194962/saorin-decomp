#include <windows.h>

// SYMBOL 0x4056BD sub_4056bd
// SYMBOL 0x406CF9 font_release
// SYMBOL 0x4071E3 sub_4071e3
// SYMBOL 0x40F8C6 sub_40f8c6
// SYMBOL 0x41F73B sub_41f73b
// SYMBOL 0x4287BD sub_4287bd
// SYMBOL 0x459EBC g_459ebc
// SYMBOL 0x45A710 g_text_dc
// SYMBOL 0x45A714 g_45a714

int sub_4056bd();
int font_release();
int sub_4071e3();
int sub_40f8c6();
int sub_41f73b();
int sub_4287bd();
extern int g_459ebc;
extern int g_text_dc;
extern int g_45a714;

// FUNCTION 0x41F69F
int sub_41f69f(void)
{
    KillTimer(g_459ebc, 1);
    sub_41f73b();
    sub_4071e3();
    sub_4287bd();
    font_release();
    sub_40f8c6(g_text_dc);
    GlobalUnlock(g_45a714);
    GlobalFree(g_45a714);
    sub_4056bd(g_459ebc);
    ReleaseDC(g_459ebc, g_text_dc);
    PostQuitMessage(0);
}
