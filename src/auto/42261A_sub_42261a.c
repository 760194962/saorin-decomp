#include <windows.h>

// SYMBOL 0x41BF07 sub_41bf07
// SYMBOL 0x42795C sub_42795c
// SYMBOL 0x456550 g_456550
// SYMBOL 0x456554 g_456554
// SYMBOL 0x45A6E8 g_45a6e8
// SYMBOL 0x45ABB4 g_45abb4
// SYMBOL 0x45ADD0 g_45add0
// SYMBOL 0x45CF0C g_45cf0c

int sub_41bf07();
int sub_42795c();
extern int g_456550;
extern int g_456554;
extern int g_45a6e8;
extern int g_45abb4;
extern int g_45add0;
extern int g_45cf0c;

// FUNCTION 0x42261A
int sub_42261a(void)
{
    int p;

    p = 0;
    if (!g_45cf0c) {
        return p;
    }
    if (!g_45abb4 && sub_41bf07(g_45add0, g_45a6e8) == 1) {
        p = 1;
        g_456554 += sub_42795c(g_456550, 0, 0, g_456554, 1);
    }
    return p;
}
