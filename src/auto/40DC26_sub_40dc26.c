#include <windows.h>

// SYMBOL 0x428721 sub_428721
// SYMBOL 0x43CD40 g_43cd40

int sub_428721();
extern int g_43cd40[];

// FUNCTION 0x40DC26
int sub_40dc26(void)
{
    int p;

    for (p = 0; p < 6; p++) {
        sub_428721(g_43cd40[p]);
    }
}
