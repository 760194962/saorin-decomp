#include <windows.h>

// SYMBOL 0x4126F6 sub_4126f6
// SYMBOL 0x43CF98 g_43cf98
// SYMBOL 0x43CF9C g_43cf9c
// SYMBOL 0x45A218 g_45a218
// SYMBOL 0x45B288 g_45b288

int sub_4126f6();
extern int g_43cf98;
extern int g_43cf9c;
extern int g_45a218;
extern int g_45b288;

// FUNCTION 0x411270
int sub_411270(void)
{
    sub_4126f6(g_43cf98, g_43cf9c, 0, 0, g_45a218, g_45b288, 0);
    g_43cf98++;
    g_43cf9c--;
    if (g_43cf98 == 640) {
        g_43cf98 = 0;
        g_43cf9c = 640;
    }
}
