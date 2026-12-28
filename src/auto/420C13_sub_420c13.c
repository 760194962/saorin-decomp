#include <windows.h>

// SYMBOL 0x41BF07 sub_41bf07
// SYMBOL 0x42795C sub_42795c
// SYMBOL 0x456544 g_456544
// SYMBOL 0x456548 g_456548
// SYMBOL 0x45A6E8 g_45a6e8
// SYMBOL 0x45ABB4 g_45abb4
// SYMBOL 0x45ADD0 g_45add0
// SYMBOL 0x45CEF0 g_45cef0

int sub_41bf07();
int sub_42795c();
extern int g_456544;
extern int g_456548;
extern int g_45a6e8;
extern int g_45abb4;
extern int g_45add0;
extern int g_45cef0;

// FUNCTION 0x420C13
int sub_420c13(void)
{
    int p;

    p = 0;
    if (!g_45cef0) {
        return p;
    }
    if (!g_45abb4 && sub_41bf07(g_45add0, g_45a6e8) == 1) {
        p = 1;
        g_456544 += sub_42795c(g_456548, 0, 0, g_456544, 0);
    }
    return p;
}
