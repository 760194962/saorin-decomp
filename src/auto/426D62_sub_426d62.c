#include <windows.h>

// SYMBOL 0x426448 sub_426448
// SYMBOL 0x4265B4 sub_4265b4
// SYMBOL 0x426CC6 sub_426cc6
// SYMBOL 0x42890E sub_42890e
// SYMBOL 0x45A76C g_45a76c
// SYMBOL 0x45AB74 g_45ab74

int sub_426448();
int sub_4265b4();
int sub_426cc6();
int sub_42890e();
extern int g_45a76c;
extern int g_45ab74;

// FUNCTION 0x426D62
int sub_426d62(void)
{
    int p;
    int a;
    int b;
    unsigned char c;

    if (g_45ab74 == 9) {
        return;
    }
    sub_42890e(0);
    sub_426cc6();
    sub_4265b4(0);
    p = 1;
    while (1) {
        if (g_45ab74 == 9) {
            return;
        }
        sub_426448((int)&b, (int)&a, (int)&c);
        if (c & 32) {
            return;
        }
        if (g_45a76c == 1) {
            g_45a76c = 0;
            p = 1;
        }
        if (p == 1) {
            p = 0;
            sub_426cc6();
        }
    }
}
