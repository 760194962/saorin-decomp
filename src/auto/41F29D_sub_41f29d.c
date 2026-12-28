#include <windows.h>

// SYMBOL 0x405FD6 sub_405fd6
// SYMBOL 0x45A770 g_45a770
// SYMBOL 0x45AA8C g_45aa8c
// SYMBOL 0x45AA90 g_45aa90
// SYMBOL 0x45AAFC g_45aafc
// SYMBOL 0x45AB90 g_45ab90
// SYMBOL 0x45ABAC g_45abac
// SYMBOL 0x45AC98 g_45ac98
// SYMBOL 0x45ACA8 g_45aca8
// SYMBOL 0x45ADE0 g_45ade0

int sub_405fd6();
extern int g_45a770;
extern int g_45aa8c;
extern int g_45aa90;
extern int g_45aafc;
extern int g_45ab90;
extern int g_45abac;
extern int g_45ac98;
extern int g_45aca8;
extern int g_45ade0[];

// FUNCTION 0x41F29D
int sub_41f29d(void)
{
    int p;

    if (g_45ab90) {
        GlobalUnlock(g_45ab90);
        GlobalFree(g_45ab90);
        g_45ab90 = 0;
        g_45aca8 = 0;
    }
    if (g_45abac) {
        GlobalUnlock(g_45abac);
        GlobalFree(g_45abac);
        g_45abac = 0;
        g_45aafc = 0;
    }
    if (g_45ac98) {
        GlobalUnlock(g_45ac98);
        GlobalFree(g_45ac98);
        g_45ac98 = 0;
        g_45a770 = 0;
    }
    if (g_45aa8c) {
        GlobalUnlock(g_45aa8c);
        GlobalFree(g_45aa8c);
        g_45aa8c = 0;
        g_45aa90 = 0;
    }
    for (p = 0; p < 10; p++) {
        sub_405fd6(g_45ade0[p]);
    }
}
