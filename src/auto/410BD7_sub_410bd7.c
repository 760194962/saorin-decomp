#include <windows.h>

// SYMBOL 0x417DDF sub_417ddf
// SYMBOL 0x45AE70 g_45ae70
// SYMBOL 0x45C520 g_45c520

int sub_417ddf();
extern int g_45ae70;
extern int g_45c520;

// FUNCTION 0x410BD7
int sub_410bd7(void)
{
    sub_417ddf((int)&g_45c520, (int)&g_45ae70, 1024);
}
