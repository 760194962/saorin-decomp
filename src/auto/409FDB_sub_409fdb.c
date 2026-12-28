#include <windows.h>

// SYMBOL 0x40FC00 sub_40fc00
// SYMBOL 0x40FC76 sub_40fc76
// SYMBOL 0x41002F sub_41002f
// SYMBOL 0x45A224 g_45a224
// SYMBOL 0x45A710 g_text_dc
// SYMBOL 0x45B284 g_45b284

int sub_40fc00();
int sub_40fc76();
int sub_41002f();
extern int g_45a224;
extern int g_text_dc;
extern int g_45b284;

// FUNCTION 0x409FDB
int sub_409fdb(int a1, int a2, int a3, int a4, int a5)
{
    int p;

    WaitForSingleObject(g_45a224, -1);
    sub_40fc00(0);
    if (a1) {
        for (p = 48; p <= 63; p++) {
            sub_40fc76(p);
        }
    }
    if (a2) {
        for (p = 64; p <= 79; p++) {
            sub_40fc76(p);
        }
    }
    if (a3) {
        for (p = 80; p <= 95; p++) {
            sub_40fc76(p);
        }
    }
    if (a4) {
        for (p = 96; p <= 111; p++) {
            sub_40fc76(p);
        }
    }
    for (p = 0; p <= 200; p += 50) {
        sub_41002f(g_text_dc, p, 7);
    }
    Sleep(a5);
    for (p = 200; p >= 0; p -= 50) {
        sub_41002f(g_text_dc, p, 7);
    }
    g_45b284 = 0;
    ReleaseSemaphore(g_45a224, 1, 0);
}
