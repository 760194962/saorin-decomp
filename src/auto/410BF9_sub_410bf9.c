#include <windows.h>

// SYMBOL 0x409F95 sub_409f95
// SYMBOL 0x417DDF sub_417ddf
// SYMBOL 0x45A2D0 g_45a2d0
// SYMBOL 0x45AE70 g_45ae70
// SYMBOL 0x45C520 g_45c520

int sub_409f95();
int sub_417ddf();
extern int g_45a2d0;
extern int g_45ae70;
extern int g_45c520;

// FUNCTION 0x410BF9
int sub_410bf9(void)
{
    sub_417ddf((int)&g_45ae70, (int)&g_45c520, 1024);
    sub_417ddf((int)&g_45a2d0, (int)&g_45c520, 1024);
    sub_409f95();
}
