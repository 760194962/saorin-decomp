#include <windows.h>

// SYMBOL 0x42795C sub_42795c
// SYMBOL 0x42890E sub_42890e
// SYMBOL 0x43FF08 g_43ff08
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45ABB4 g_45abb4
// SYMBOL 0x45CF08 g_45cf08

int sub_42795c();
int sub_42890e();
extern int g_43ff08[];
extern int g_45ab74;
extern int g_45abb4;
extern int g_45cf08;

// FUNCTION 0x421D2D
int sub_421d2d(int a1, int a2, int a3)
{
    int p;

    if (!g_45cf08) {
        return;
    }
    if (g_45ab74 == 9) {
        return;
    }
    g_45abb4 = 0;
    sub_42890e(0);
    p = g_43ff08[a1];
    sub_42795c(p, a2, a3, 0, 0);
}
