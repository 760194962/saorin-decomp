#include <windows.h>

// SYMBOL 0x41797E sub_41797e
// SYMBOL 0x422726 sub_422726
// SYMBOL 0x45A774 g_45a774
// SYMBOL 0x45A880 g_45a880
// SYMBOL 0x45A888 g_45a888
// SYMBOL 0x45ADC8 g_45adc8
// SYMBOL 0x45ADCC g_45adcc
// SYMBOL 0x45B278 g_45b278
// SYMBOL 0x45B27C g_45b27c

int sub_41797e();
int sub_422726();
extern int g_45a774;
extern int g_45a880;
extern int g_45a888;
extern int g_45adc8;
extern int g_45adcc;
extern int g_45b27c;
extern int g_45b278;

// FUNCTION 0x4229A8
int sub_4229a8(void)
{
    int p;

    switch (g_45a888) {
    case 1:
        if (!g_45a774 && g_45b278 >= 20 || g_45a774 == 1 && g_45adc8 >= 34) {
            sub_422726(11);
        } else {
            switch (g_45a880) {
            case 0:
                sub_422726(30);
                break;
            case 1:
                sub_422726(31);
                break;
            case 2:
                sub_422726(32);
                break;
            case 3:
                sub_422726(33);
                break;
            case 4:
                sub_422726(34);
                break;
            case 5:
                sub_422726(35);
                break;
            case 6:
                sub_422726(36);
                break;
            }
        }
        return;
    case 2:
        if (!g_45a774 && g_45b278 == g_45b27c || g_45a774 == 1 && g_45adcc == g_45adc8) {
            if ((unsigned)((unsigned)sub_41797e(2) % 100) < 50) {
                sub_422726(15);
            } else {
                sub_422726(16);
            }
        } else if (!g_45a774 && g_45b27c >= 20 || g_45a774 == 1 && g_45adcc >= 34) {
            sub_422726(10);
        } else {
            p = (unsigned)sub_41797e(2) % 30;
            if (p >= 0 && p <= 9) {
                sub_422726(12);
            } else if (p >= 10 && p <= 19) {
                sub_422726(13);
            } else if (p >= 20 && p <= 29) {
                sub_422726(14);
            }
        }
        return;
    }
}
