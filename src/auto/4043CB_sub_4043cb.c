#include <windows.h>

// SYMBOL 0x40FC00 sub_40fc00
// SYMBOL 0x40FCA5 sub_40fca5
// SYMBOL 0x41002F sub_41002f
// SYMBOL 0x41BEF1 sub_41bef1
// SYMBOL 0x41BF07 sub_41bf07
// SYMBOL 0x45A224 g_45a224
// SYMBOL 0x45A710 g_text_dc

int sub_40fc00();
int sub_40fca5();
int sub_41002f();
int sub_41bef1();
int sub_41bf07();
extern int g_45a224;
extern int g_text_dc;

// FUNCTION 0x4043CB
int sub_4043cb(int a1)
{
    int p;
    int a;

    WaitForSingleObject(g_45a224, -1);
    sub_40fc00(1);
    for (a = 16; a < 32; a++) {
        sub_40fca5(a);
    }
    for (a = 0; a <= 255; a += 5) {
        sub_41bef1((int)&p);
        sub_41002f(g_text_dc, a, 15);
        while (1) {
            if (sub_41bf07(a1, p) == 1) {
                break;
            }
        }
    }
    ReleaseSemaphore(g_45a224, 1, 0);
}
