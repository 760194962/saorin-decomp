#include <windows.h>

// SYMBOL 0x41BEF1 sub_41bef1
// SYMBOL 0x41BF07 sub_41bf07
// SYMBOL 0x426448 sub_426448
// SYMBOL 0x4265B4 sub_4265b4
// SYMBOL 0x45AB74 g_45ab74

int sub_41bef1();
int sub_41bf07();
int sub_426448();
int sub_4265b4();
extern int g_45ab74;

// FUNCTION 0x418E56
int sub_418e56(int a1, int a2)
{
    int p;
    int a;
    int b;
    unsigned char c;

    if (*(int *)a1 == 1) {
        return;
    }
    sub_4265b4(0);
    sub_41bef1((int)&p);
    while (1) {
        sub_426448((int)&b, (int)&a, (int)&c);
        if (c & 16) {
            *(int *)a1 = 1;
            return;
        }
        if (c & 32) {
            *(int *)a1 = 1;
            return;
        }
        if (g_45ab74 == 9) {
            *(int *)a1 = 1;
            return;
        }
        if (sub_41bf07(p, a2) == 1) {
            return;
        }
    }
}
