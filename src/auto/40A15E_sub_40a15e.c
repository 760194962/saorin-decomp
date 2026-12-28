#include <windows.h>

// SYMBOL 0x40FC00 sub_40fc00
// SYMBOL 0x40FCA5 sub_40fca5
// SYMBOL 0x41002F sub_41002f
// SYMBOL 0x41BEF1 sub_41bef1
// SYMBOL 0x41BF07 sub_41bf07
// SYMBOL 0x45A224 g_45a224
// SYMBOL 0x45A710 g_text_dc
// SYMBOL 0x45AC84 g_45ac84
// SYMBOL 0x45B284 g_45b284

int sub_40fc00();
int sub_40fca5();
int sub_41002f();
int sub_41bef1();
int sub_41bf07();
extern int g_45a224;
extern int g_text_dc;
extern int g_45ac84;
extern int g_45b284;

// FUNCTION 0x40A15E
int sub_40a15e(int a1, int a2, int a3, int a4, int a5)
{
    int p;
    int a;

    WaitForSingleObject(g_45a224, -1);
    sub_40fc00(1);
    if (a1) {
        for (a = 48; a <= 63; a++) {
            sub_40fca5(a);
        }
    }
    if (a2) {
        for (a = 64; a <= 79; a++) {
            sub_40fca5(a);
        }
    }
    if (a3) {
        for (a = 80; a <= 95; a++) {
            sub_40fca5(a);
        }
    }
    if (a4) {
        for (a = 96; a <= 111; a++) {
            sub_40fca5(a);
        }
    }
    for (a = 255; a >= 0; a -= 5) {
        sub_41bef1((int)&p);
        sub_41002f(g_text_dc, a, 15);
        while (1) {
            if (sub_41bf07(a5, p) == 1) {
                break;
            }
        }
    }
    g_45b284 = 0;
    g_45ac84 = 1;
    ReleaseSemaphore(g_45a224, 1, 0);
}
