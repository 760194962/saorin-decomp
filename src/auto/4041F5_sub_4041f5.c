#include <windows.h>

// SYMBOL 0x404132 sub_404132
// SYMBOL 0x42795C sub_42795c
// SYMBOL 0x42890E sub_42890e
// SYMBOL 0x439B48 g_439b48
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45ABB4 g_45abb4

int sub_404132();
int sub_42795c();
int sub_42890e();
extern int g_439b48[];
extern int g_45ab74;
extern int g_45abb4;

// FUNCTION 0x4041F5
int sub_4041f5(int a1, int a2, int a3, int a4)
{
    int p;

    g_45abb4 = 0;
    if (g_45ab74 == 9) {
        return;
    }
    if (a4 == 1) {
        sub_42890e(0);
    }
    p = g_439b48[a1];
    sub_42795c(p, a2, a3, 0, 0);
    sub_404132();
}
