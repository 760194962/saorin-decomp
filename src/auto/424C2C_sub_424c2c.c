#include <windows.h>

// SYMBOL 0x41BEF1 sub_41bef1
// SYMBOL 0x41BF07 sub_41bf07
// SYMBOL 0x451234 g_451234
// SYMBOL 0x4596F4 g_4596f4
// SYMBOL 0x45A710 g_text_dc
// SYMBOL 0x45A75C g_45a75c
// SYMBOL 0x45A760 g_45a760
// SYMBOL 0x45AA84 g_45aa84
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4

int sub_41bef1();
int sub_41bf07();
extern int g_451234;
extern int g_4596f4;
extern int g_text_dc;
extern int g_45a75c;
extern int g_45a760;
extern int g_45aa84;
extern int g_45aba8;
extern int g_45abc4;

// FUNCTION 0x424C2C
int sub_424c2c(void)
{
    while (1) {
        if (sub_41bf07(g_451234, 40)) {
            break;
        }
    }
    StretchDIBits(g_text_dc, 0, 0, g_45a75c, g_45a760, 0, 0, g_45aba8, g_45abc4, g_45aa84, g_4596f4, 1, 0xcc0020);
    sub_41bef1((int)&g_451234);
}
