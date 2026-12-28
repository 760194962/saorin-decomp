#include <windows.h>

// SYMBOL 0x417DDF sub_417ddf
// SYMBOL 0x45A2BC g_45a2bc
// SYMBOL 0x45ABD0 g_45abd0

int sub_417ddf();
extern int g_45a2bc;
extern int g_45abd0;

// FUNCTION 0x426645
int sub_426645(int a1)
{
    WaitForSingleObject(g_45a2bc, -1);
    sub_417ddf((int)&g_45abd0, a1, 128);
    ReleaseSemaphore(g_45a2bc, 1, 0);
}
