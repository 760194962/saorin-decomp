#include <windows.h>

// SYMBOL 0x406720 sub_406720
// SYMBOL 0x459EBC g_459ebc

int sub_406720();
extern int g_459ebc;

// FUNCTION 0x40EDB0
int sub_40edb0(void)
{
    sub_406720();
    PostMessageA(g_459ebc, 2, 0, 0);
    return 0;
}
