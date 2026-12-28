#include <windows.h>

// SYMBOL 0x406BD9 sub_406bd9
// SYMBOL 0x427FD7 sub_427fd7
// SYMBOL 0x427FFE sub_427ffe
// SYMBOL 0x45A2AC g_45a2ac
// SYMBOL 0x45AB6C g_45ab6c
// SYMBOL 0x45ABB4 g_45abb4
// SYMBOL 0x45ADD0 g_45add0
// SYMBOL 0x45B294 g_45b294

int sub_406bd9();
int sub_427fd7();
int sub_427ffe();
extern int g_45a2ac;
extern int g_45ab6c;
extern int g_45abb4;
extern int g_45add0;
extern int g_45b294;

// FUNCTION 0x427F7C
int sub_427f7c(void)
{
    g_45a2ac = 0;
    g_45ab6c = 0;
    g_45abb4 = 0;
    g_45b294 = 0;
    g_45add0 = 0;
    sub_427fd7(0);
    sub_427ffe(0);
    sub_406bd9(24);
}
