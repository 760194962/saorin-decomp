#include <windows.h>

// SYMBOL 0x40DFF0 sub_40dff0
// SYMBOL 0x45A720 g_45a720
// SYMBOL 0x45AAC8 g_45aac8

int sub_40dff0();
extern int g_45a720;
extern int g_45aac8;

// FUNCTION 0x4078A0
int sub_4078a0(void)
{
    int p;

    g_45aac8 = 1;
    g_45a720 = 8;
    for (p = 0; p < 9; p += 2) {
        sub_40dff0();
        g_45a720 -= 2;
    }
    Sleep(1000);
    for (p = 0; p < 9; p += 2) {
        g_45a720 += 2;
        sub_40dff0();
    }
    g_45aac8 = 0;
}
