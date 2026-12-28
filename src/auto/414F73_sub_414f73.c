#include <windows.h>

// SYMBOL 0x415063 sub_415063
// SYMBOL 0x43D080 g_43d080
// SYMBOL 0x43D238 g_43d238

int sub_415063();
extern int g_43d080[];
extern int g_43d238[];

// FUNCTION 0x414F73
int sub_414f73(int a1, int a2, int a3)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e[1];

    if (a1 <= 999) {
        e[0] = a1 / 100;
        p = a1 % 100;
        d = p / 10;
        c = a1 % 10;
        if (e[0]) {
            b = 0;
        } else if (d) {
            b = 1;
        } else {
            b = 2;
        }
    } else {
        e[0] = 10;
        d = 10;
        c = 10;
        b = 0;
    }
    for (a = b; a < 3; a++) {
        sub_415063((int)g_43d080 + e[a] * 40, g_43d238[a] + a2, a3);
    }
}
