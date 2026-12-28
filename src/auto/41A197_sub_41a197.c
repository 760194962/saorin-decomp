#include <windows.h>

// SYMBOL 0x405B8D sub_405b8d
// SYMBOL 0x41E7E0 sub_41e7e0
// SYMBOL 0x4271EF sub_4271ef
// SYMBOL 0x45AAAC g_45aaac
// SYMBOL 0x45AAB0 g_45aab0

int sub_405b8d();
int sub_41e7e0();
int sub_4271ef();
extern int g_45aaac;
extern int g_45aab0;

// FUNCTION 0x41A197
int sub_41a197(void)
{
    sub_405b8d(g_45aaac, 0);
    Sleep(800);
    sub_405b8d(g_45aaac, 0);
    Sleep(800);
    sub_405b8d(g_45aaac, 0);
    Sleep(800);
    sub_4271ef(1);
    sub_41e7e0();
    sub_405b8d(g_45aab0, 0);
    sub_4271ef(2);
    sub_41e7e0();
    sub_4271ef(3);
    sub_41e7e0();
}
