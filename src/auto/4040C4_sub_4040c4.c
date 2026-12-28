#include <windows.h>

// SYMBOL 0x41BF07 sub_41bf07
// SYMBOL 0x426448 sub_426448
// SYMBOL 0x45AB74 g_45ab74

int sub_41bf07();
int sub_426448();
extern int g_45ab74;

// FUNCTION 0x4040C4
int sub_4040c4(int a1, int a2)
{
    int p;
    int a;
    unsigned char b;

    while (1) {
        sub_426448((int)&a, (int)&p, (int)&b);
        if (b & 16) {
            g_45ab74 = 9;
        }
        if (g_45ab74 == 9) {
            return;
        }
        if (sub_41bf07(a1, a2) == 1) {
            return;
        }
    }
}
