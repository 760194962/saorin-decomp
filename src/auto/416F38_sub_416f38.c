#include <windows.h>

// SYMBOL 0x41342A sub_41342a
// SYMBOL 0x45A770 g_45a770
// SYMBOL 0x45AA90 g_45aa90

int sub_41342a();
extern int g_45a770;
extern int g_45aa90;

// FUNCTION 0x416F38
int sub_416f38(void)
{
    int p;
    int a;
    int b;

    p = g_45a770;
    if ((unsigned)*(int *)p > 28) {
        a = *(int *)(p + 116);
        b = (unsigned)a / 2 * 2 + g_45a770;
        sub_41342a(336, 16, b, 0, 0, g_45aa90, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
    if ((unsigned)*(int *)p > 29) {
        a = *(int *)(p + 120);
        b = (unsigned)a / 2 * 2 + g_45a770;
        sub_41342a(336, 64, b, 0, 0, g_45aa90, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
}
