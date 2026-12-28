#include <windows.h>

// SYMBOL 0x41342A sub_41342a
// SYMBOL 0x45A770 g_45a770
// SYMBOL 0x45AA90 g_45aa90
// SYMBOL 0x45CF0C g_45cf0c

int sub_41342a();
extern int g_45a770;
extern int g_45aa90;
extern int g_45cf0c;

// FUNCTION 0x42269D
int sub_42269d(void)
{
    int p;
    int a;
    int b;

    if (!g_45cf0c) {
        return;
    }
    p = g_45a770;
    if ((unsigned)*(int *)p > 43) {
        a = *(int *)(p + 176);
        b = (unsigned)a / 2 * 2 + g_45a770;
        sub_41342a(192, 304, b, 0, 0, g_45aa90, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
}
