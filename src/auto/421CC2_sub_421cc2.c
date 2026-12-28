#include <windows.h>

// SYMBOL 0x42795C sub_42795c
// SYMBOL 0x42890E sub_42890e
// SYMBOL 0x43FE68 g_43fe68
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45ABB4 g_45abb4
// SYMBOL 0x45D1E0 g_45d1e0

int sub_42795c();
int sub_42890e();
extern int g_43fe68[];
extern int g_45ab74;
extern int g_45abb4;
extern int g_45d1e0;

// FUNCTION 0x421CC2
int sub_421cc2(int a1, int a2, int a3)
{
    int p;

    if (!g_45d1e0) {
        return;
    }
    if (g_45ab74 == 9) {
        return;
    }
    g_45abb4 = 0;
    sub_42890e(26);
    p = g_43fe68[a1];
    sub_42795c(p, a2, a3, 0, 26);
}
