#include <windows.h>

// SYMBOL 0x40F8EF sub_40f8ef
// SYMBOL 0x40F99A sub_40f99a
// SYMBOL 0x40FC00 sub_40fc00
// SYMBOL 0x40FC76 sub_40fc76
// SYMBOL 0x41002F sub_41002f
// SYMBOL 0x410916 sub_410916
// SYMBOL 0x41BEF1 sub_41bef1
// SYMBOL 0x41BF07 sub_41bf07
// SYMBOL 0x45A224 g_45a224
// SYMBOL 0x45A2A0 g_45a2a0
// SYMBOL 0x45A710 g_text_dc
// SYMBOL 0x45AB78 g_45ab78
// SYMBOL 0x45B284 g_45b284

int sub_40f8ef();
int sub_40f99a();
int sub_40fc00();
int sub_40fc76();
int sub_41002f();
int sub_410916();
int sub_41bef1();
int sub_41bf07();
extern int pad0, pad1;     // moves the symbols that follow in the compiler's memory
extern int g_45a224;
extern int g_45a2a0;
extern int g_text_dc;
extern int g_45ab78;
extern int g_45b284;

// FUNCTION 0x409AD6
int sub_409ad6(int a1, int a2, int a3)
{
    int a;
    int p;

    WaitForSingleObject(g_45a224, -1);
    sub_40fc00(0);
    for (a = 16; a < 48; a++) {
        sub_40fc76(a);
    }
    g_45a2a0 -= g_45a2a0 % 5;
    a1 -= a1 % 5;
    sub_410916(g_text_dc, 0, 15);
    if (g_45ab78 == 1 && a2 == 1) {
        if (g_45a2a0 <= a1) {
            for (a = g_45a2a0; a <= a1; a += 5) {
                sub_41bef1((int)&p);
                sub_41002f(g_text_dc, a, 15);
                while (1) {
                    if (sub_41bf07(a3, p) == 1) {
                        break;
                    }
                }
            }
        } else {
            for (a = g_45a2a0; a >= a1; a -= 5) {
                sub_41bef1((int)&p);
                sub_41002f(g_text_dc, a, 15);
                while (1) {
                    if (sub_41bf07(a3, p) == 1) {
                        break;
                    }
                }
            }
        }
    } else if (!g_45ab78 && !a2) {
        if (g_45a2a0 <= a1) {
            for (a = g_45a2a0; a <= a1; a += 5) {
                sub_41bef1((int)&p);
                sub_41002f(g_text_dc, a, 7);
                while (1) {
                    if (sub_41bf07(a3, p) == 1) {
                        break;
                    }
                }
            }
        } else {
            for (a = g_45a2a0; a >= a1; a -= 5) {
                sub_41bef1((int)&p);
                sub_41002f(g_text_dc, a, 7);
                while (1) {
                    if (sub_41bf07(a3, p) == 1) {
                        break;
                    }
                }
            }
        }
    } else if (g_45ab78 == 1 && !a2) {
        for (a = g_45a2a0; a >= 0; a -= 5) {
            sub_41bef1((int)&p);
            sub_41002f(g_text_dc, a, 15);
            while (1) {
                if (sub_41bf07(a3, p) == 1) {
                    break;
                }
            }
        }
        for (a = 0; a <= a1; a += 5) {
            sub_41bef1((int)&p);
            sub_41002f(g_text_dc, a, 7);
            while (1) {
                if (sub_41bf07(a3, p) == 1) {
                    break;
                }
            }
        }
    } else if (!g_45ab78 && a2 == 1) {
        for (a = g_45a2a0; a >= 0; a -= 5) {
            sub_41bef1((int)&p);
            sub_41002f(g_text_dc, a, 7);
            while (1) {
                if (sub_41bf07(a3, p) == 1) {
                    break;
                }
            }
        }
        for (a = 0; a <= a1; a += 5) {
            sub_41bef1((int)&p);
            sub_41002f(g_text_dc, a, 15);
            while (1) {
                if (sub_41bf07(a3, p) == 1) {
                    break;
                }
            }
        }
    }
    g_45a2a0 = a1;
    g_45ab78 = a2;
    if (g_45ab78 == 1) {
        sub_410916(g_text_dc, g_45a2a0, 15);
    } else {
        sub_410916(g_text_dc, g_45a2a0, 7);
    }
    sub_40f99a();
    sub_40f8ef(g_text_dc);
    g_45b284 = 0;
    ReleaseSemaphore(g_45a224, 1, 0);
}
