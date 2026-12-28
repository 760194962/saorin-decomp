#include <windows.h>

// SYMBOL 0x40A770 sub_40a770
// SYMBOL 0x420C13 sub_420c13
// SYMBOL 0x426448 sub_426448
// SYMBOL 0x4265B4 sub_4265b4
// SYMBOL 0x42890E sub_42890e
// SYMBOL 0x429B57 sub_429b57
// SYMBOL 0x429BE3 sub_429be3
// SYMBOL 0x43F760 g_43f760
// SYMBOL 0x456544 g_456544
// SYMBOL 0x456548 g_456548
// SYMBOL 0x45A2AC g_45a2ac
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45ABB4 g_45abb4
// SYMBOL 0x45B294 g_45b294
// SYMBOL 0x45CEF0 g_45cef0

int sub_40a770();
int sub_420c13();
int sub_426448();
int sub_4265b4();
int sub_42890e();
int sub_429b57();
int sub_429be3();
extern int g_43f760[];
extern int g_456544;
extern int g_456548;
extern int g_45a2ac;
extern int g_45ab74;
extern int g_45abb4;
extern int g_45b294;
extern int g_45cef0;

// FUNCTION 0x420C96
int sub_420c96(int a1)
{
    int p;
    int a;
    unsigned char b;

    sub_4265b4(0);
    g_45abb4 = 0;
    sub_42890e(0);
    g_45cef0 = 1;
    g_456544 = 0;
    sub_429b57(1, 1);
    g_456548 = g_43f760[a1];
    while (1) {
        if (g_45ab74 == 9) {
            break;
        }
        sub_426448((int)&a, (int)&p, (int)&b);
        sub_420c13();
        sub_429be3();
        if (g_45abb4 == 1) {
            sub_429b57(0, 0);
        } else {
            sub_429b57(0, 1);
        }
        sub_40a770();
        if (b & 32) {
            if (!g_45abb4) {
                g_45a2ac = 1;
            }
            g_45abb4 = 0;
        }
        if (b & 16) {
            g_45ab74 = 9;
        }
        if (g_45b294 == 1) {
            break;
        }
    }
    g_45cef0 = 0;
    sub_429b57(1, 0);
    sub_40a770();
}
