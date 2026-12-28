#include <windows.h>

// SYMBOL 0x427E98 sub_427e98
// SYMBOL 0x42890E sub_42890e
// SYMBOL 0x43F298 g_43f298
// SYMBOL 0x43F2B8 g_43f2b8
// SYMBOL 0x43F4C8 g_43f4c8
// SYMBOL 0x43F560 g_43f560
// SYMBOL 0x43F598 g_43f598
// SYMBOL 0x45A6F0 g_45a6f0
// SYMBOL 0x45B274 g_45b274

int sub_427e98();
int sub_42890e();
extern int g_43f298[];
extern int g_43f2b8[];
extern int g_43f4c8[];
extern int g_43f560[];
extern int g_43f598;
extern int g_45a6f0;
extern int g_45b274;

// FUNCTION 0x420A42
int sub_420a42(int a1)
{
    int p;
    int a;

    g_45a6f0 = g_43f560[a1];
    p = a1 * 32 + (int)&g_43f598;
    for (a = 1; g_45a6f0 + 1 > a; a++) {
        sub_42890e(g_43f298[a]);
        sub_427e98(g_43f4c8[*(int *)p], 0, 0, 17, 19, 20, g_43f298[a]);
        sub_42890e(g_43f2b8[a]);
        sub_427e98(g_43f4c8[*(int *)p], 0, 0, 20, 21, 20, g_43f2b8[a]);
        p += 4;
    }
    if (!a1) {
        g_45b274 = 1;
        return;
    }
    g_45b274 = 0;
}
