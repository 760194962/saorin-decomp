#include <windows.h>

// SYMBOL 0x41797E sub_41797e
// SYMBOL 0x422726 sub_422726
// SYMBOL 0x45AB88 g_45ab88
// SYMBOL 0x45AB8C g_45ab8c

int sub_41797e();
int sub_422726();
extern int g_45ab88;
extern int g_45ab8c;

// FUNCTION 0x422C0C
int sub_422c0c(int a1)
{
    int p;

    p = (unsigned)sub_41797e(2) % 40;
    switch (a1) {
    case 0:
        if (g_45ab88 == 2) {
            if (p >= 0 && p <= 9) {
                sub_422726(40);
            } else if (p >= 10 && p <= 19) {
                sub_422726(41);
            } else if (p >= 20 && p <= 29) {
                sub_422726(42);
            } else if (p >= 30 && p <= 39) {
            }
        }
        if (g_45ab88 == 3) {
            if (p >= 0 && p <= 9) {
                sub_422726(46);
            } else if (p >= 10 && p <= 19) {
                sub_422726(47);
            } else if (p >= 20 && p <= 29) {
                sub_422726(48);
            } else if (p >= 30 && p <= 39) {
            }
        }
        return;
    case 1:
        if (g_45ab8c == 2) {
            if (p >= 0 && p <= 9) {
                sub_422726(43);
            } else if (p >= 10 && p <= 19) {
                sub_422726(44);
            } else if (p >= 20 && p <= 29) {
                sub_422726(45);
            } else if (p >= 30 && p <= 39) {
            }
        }
        if (g_45ab8c == 3) {
            if (p >= 0 && p <= 9) {
                sub_422726(49);
            } else if (p >= 10 && p <= 19) {
                sub_422726(50);
            } else if (p >= 20 && p <= 29) {
                sub_422726(51);
            } else if (p >= 30 && p <= 39) {
            }
        }
        return;
    }
}
