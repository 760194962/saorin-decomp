#include <windows.h>

// SYMBOL 0x41342A sub_41342a
// SYMBOL 0x43D370 g_43d370
// SYMBOL 0x43D378 g_43d378
// SYMBOL 0x43D3E0 g_43d3e0
// SYMBOL 0x45A770 g_45a770
// SYMBOL 0x45AA90 g_45aa90
// SYMBOL 0x45AB68 g_45ab68

int sub_41342a();
extern int g_43d370[];
extern int g_43d378[];
extern int g_43d3e0[];
extern int g_45a770;
extern int g_45aa90;
extern int g_45ab68;

// FUNCTION 0x417004
int sub_417004(int a1, int a2)
{
    int p;
    int a;
    int b;

    if (!g_45ab68) {
        return;
    }
    if (a2 > 24) {
        return;
    }
    if (a2 == 24) {
        a1 = 1;
    }
    p = g_45a770;
    if ((unsigned)g_43d370[a1] < *(int *)p) {
        a = *(int *)(p + g_43d370[a1] * 4 + 4);
        b = (unsigned)a / 2 * 2 + g_45a770;
        sub_41342a(g_43d378[a2], g_43d3e0[a2], b, 0, 0, g_45aa90, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
}
