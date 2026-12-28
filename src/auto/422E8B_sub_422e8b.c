#include <windows.h>

// SYMBOL 0x41797E sub_41797e
// SYMBOL 0x422726 sub_422726
// SYMBOL 0x45A2C4 g_45a2c4

int sub_41797e();
int sub_422726();
extern int g_45a2c4;

// FUNCTION 0x422E8B
int sub_422e8b(int a1)
{
    int p;

    p = (unsigned)sub_41797e(2) % 100;
    switch (a1) {
    case 0:
        return;
    case 1:
        if (g_45a2c4 == 1) {
            if (p >= 0 && p <= 9) {
                sub_422726(52);
            } else if (p >= 10 && p <= 19) {
                sub_422726(53);
            } else if (p >= 20 && p <= 29) {
                sub_422726(54);
            } else if (p >= 30 && p <= 100) {
            }
        }
        return;
    }
}
