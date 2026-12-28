#include <windows.h>

// SYMBOL 0x428721 sub_428721
// SYMBOL 0x450558 g_450558

int sub_428721();
extern int g_450558[];

// FUNCTION 0x422450
int sub_422450(void)
{
    int p;

    for (p = 0; p < 2; p++) {
        sub_428721(g_450558[p]);
    }
}
