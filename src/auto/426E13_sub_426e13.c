#include <windows.h>

// SYMBOL 0x426448 sub_426448
// SYMBOL 0x4265B4 sub_4265b4
// SYMBOL 0x426CC6 sub_426cc6
// SYMBOL 0x42795C sub_42795c
// SYMBOL 0x42890E sub_42890e
// SYMBOL 0x4512E0 g_4512e0
// SYMBOL 0x45A76C g_45a76c
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45ABB4 g_45abb4

int sub_426448();
int sub_4265b4();
int sub_426cc6();
int sub_42795c();
int sub_42890e();
extern int g_4512e0[];
extern int g_45a76c;
extern int g_45ab74;
extern int g_45abb4;

// FUNCTION 0x426E13
int sub_426e13(int a1, int a2, int a3, int a4)
{
    int p;
    int a;
    int b;
    int c;
    unsigned char d;

    g_45abb4 = 0;
    if (g_45ab74 == 9) {
        return 0;
    }
    if (a4 == 1) {
        sub_42890e(0);
    }
    a = g_4512e0[a1];
    sub_42795c(a, a2, a3, 0, 0);
    sub_426cc6();
    sub_4265b4(0);
    p = 1;
    while (1) {
        if (g_45ab74 == 9) {
            return 0;
        }
        sub_426448((int)&c, (int)&b, (int)&d);
        if (d & 32) {
            return 0;
        } else if (d & 16) {
            return 1;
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
