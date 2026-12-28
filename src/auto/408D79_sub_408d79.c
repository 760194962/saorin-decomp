#include <windows.h>

// SYMBOL 0x4126F6 sub_4126f6
// SYMBOL 0x43C888 g_43c888
// SYMBOL 0x43C88C g_43c88c
// SYMBOL 0x45A218 g_45a218
// SYMBOL 0x45B288 g_45b288

int sub_4126f6();
extern int g_43c888;
extern int g_43c88c;
extern int g_45a218;
extern int g_45b288;

// FUNCTION 0x408D79
int sub_408d79(void)
{
    sub_4126f6(g_43c888, g_43c88c, 0, 0, g_45a218, g_45b288, 0);
    g_43c888++;
    g_43c88c--;
    if (g_43c888 == 32) {
        g_43c888 = 0;
        g_43c88c = 32;
    }
}
