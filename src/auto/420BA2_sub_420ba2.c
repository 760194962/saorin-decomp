#include <windows.h>

// SYMBOL 0x427E98 sub_427e98
// SYMBOL 0x42890E sub_42890e
// SYMBOL 0x43F298 g_43f298
// SYMBOL 0x43F748 g_43f748

int sub_427e98();
int sub_42890e();
extern int g_43f298[];
extern int g_43f748[];

// FUNCTION 0x420BA2
int sub_420ba2(void)
{
    int p;
    int a;

    a = 0;
    for (p = 21; p < 26; p++) {
        sub_42890e(g_43f298[p]);
        sub_427e98(g_43f748[a], 0, 0, 17, 16, 20, g_43f298[p]);
        a++;
    }
}
