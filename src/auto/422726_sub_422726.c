#include <windows.h>

// SYMBOL 0x40DFF0 sub_40dff0
// SYMBOL 0x42261A sub_42261a
// SYMBOL 0x426448 sub_426448
// SYMBOL 0x4265B4 sub_4265b4
// SYMBOL 0x42890E sub_42890e
// SYMBOL 0x42A5EE sub_42a5ee
// SYMBOL 0x42A6A3 sub_42a6a3
// SYMBOL 0x450580 g_450580
// SYMBOL 0x456550 g_456550
// SYMBOL 0x456554 g_456554
// SYMBOL 0x45A2AC g_45a2ac
// SYMBOL 0x45A76C g_45a76c
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45ABB4 g_45abb4
// SYMBOL 0x45B294 g_45b294
// SYMBOL 0x45CF0C g_45cf0c

int sub_40dff0();
int sub_42261a();
int sub_426448();
int sub_4265b4();
int sub_42890e();
int sub_42a5ee();
int sub_42a6a3();
extern int g_450580[];
extern int g_456550;
extern int g_456554;
extern int g_45a2ac;
extern int g_45a76c;
extern int g_45ab74;
extern int g_45abb4;
extern int g_45b294;
extern int g_45cf0c;

// FUNCTION 0x422726
int sub_422726(int a1)
{
    int p;
    int a;
    int b;
    unsigned char c;

    sub_4265b4(0);
    g_45abb4 = 0;
    sub_42890e(1);
    g_45cf0c = 1;
    g_456554 = 0;
    switch (a1) {
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 52:
    case 53:
    case 54:
        sub_42a5ee(2, 1);
        g_456550 = g_450580[a1];
        break;
    default:
        sub_42a5ee(1, 1);
        g_456550 = g_450580[a1];
        break;
        break;
    }
    while (1) {
        sub_426448((int)&b, (int)&a, (int)&c);
        p = 0;
        p |= sub_42261a();
        p |= sub_42a6a3();
        if (g_45abb4 == 1) {
            sub_42a5ee(0, 0);
        } else {
            sub_42a5ee(0, 1);
        }
        if (g_45a76c == 1) {
            p = 1;
            g_45a76c = 0;
        }
        if (p == 1) {
            sub_40dff0();
        }
        if (c & 32) {
            if (!g_45abb4) {
                g_45a2ac = 1;
            }
            g_45abb4 = 0;
        }
        if (g_45b294 == 1) {
            break;
        }
        if (g_45ab74 == 9) {
            break;
        }
    }
    g_45cf0c = 0;
    sub_42a5ee(1, 0);
    sub_40dff0();
}
