#include <windows.h>

// SYMBOL 0x40F8EF sub_40f8ef
// SYMBOL 0x40F99A sub_40f99a
// SYMBOL 0x45A224 g_45a224
// SYMBOL 0x45A710 g_text_dc
// SYMBOL 0x45B284 g_45b284

int sub_40f8ef();
int sub_40f99a();
extern int g_45a224;
extern int g_text_dc;
extern int g_45b284;

// FUNCTION 0x409F95
int sub_409f95(void)
{
    WaitForSingleObject(g_45a224, -1);
    sub_40f99a();
    sub_40f8ef(g_text_dc);
    g_45b284 = 0;
    ReleaseSemaphore(g_45a224, 1, 0);
}
