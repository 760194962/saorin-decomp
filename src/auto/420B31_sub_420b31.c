#include <windows.h>

// SYMBOL 0x427E98 sub_427e98
// SYMBOL 0x42890E sub_42890e
// SYMBOL 0x43F298 g_43f298
// SYMBOL 0x43F738 g_43f738

int sub_427e98();
int sub_42890e();
extern int g_43f298[];
extern int g_43f738[];

// FUNCTION 0x420B31
int sub_420b31(void)
{
    int p;
    int a;

    a = 0;
    for (p = 17; p < 21; p++) {
        sub_42890e(g_43f298[p]);
        sub_427e98(g_43f738[a], 0, 0, 17, 16, 20, g_43f298[p]);
        a++;
    }
}
