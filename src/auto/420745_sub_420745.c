#include <windows.h>

// SYMBOL 0x428721 sub_428721
// SYMBOL 0x43F298 g_43f298

int sub_428721();
extern int g_43f298[];

// FUNCTION 0x420745
int sub_420745(void)
{
    int p;

    for (p = 0; p < 27; p++) {
        sub_428721(g_43f298[p]);
    }
}
