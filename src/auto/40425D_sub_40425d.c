#include <windows.h>

// SYMBOL 0x404132 sub_404132
// SYMBOL 0x41BF07 sub_41bf07
// SYMBOL 0x42795C sub_42795c
// SYMBOL 0x439B48 g_439b48
// SYMBOL 0x45A6E8 g_45a6e8
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45ABB4 g_45abb4
// SYMBOL 0x45ADD0 g_45add0
// SYMBOL 0x45B294 g_45b294

int sub_404132();
int sub_41bf07();
int sub_42795c();
extern int g_439b48[];
extern int g_45a6e8;
extern int g_45ab74;
extern int g_45abb4;
extern int g_45add0;
extern int g_45b294;

// FUNCTION 0x40425D
int sub_40425d(int a1, int a2, int a3)
{
    int p;
    int a;

    p = g_439b48[a1];
    a = 0;
    g_45abb4 = 0;
    while (1) {
        if (g_45ab74 == 9) {
            return;
        }
        if (sub_41bf07(g_45add0, g_45a6e8) == 1) {
            a += sub_42795c(p, a2, a3, a, 0);
        }
        if (g_45b294 == 1) {
            return;
        }
        sub_404132();
    }
}
