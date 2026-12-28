#include <windows.h>

// SYMBOL 0x405B8D sub_405b8d
// SYMBOL 0x45AAB0 g_45aab0

int sub_405b8d();
extern int g_45aab0;

// FUNCTION 0x41A230
int sub_41a230(void)
{
    sub_405b8d(g_45aab0, 0);
    Sleep(500);
    sub_405b8d(g_45aab0, 0);
}
