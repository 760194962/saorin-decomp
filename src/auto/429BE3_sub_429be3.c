#include <windows.h>

// SYMBOL 0x41797E sub_41797e
// SYMBOL 0x41BEF1 sub_41bef1
// SYMBOL 0x41BF07 sub_41bf07
// SYMBOL 0x4595A0 g_4595a0
// SYMBOL 0x4595A8 g_4595a8

int sub_41797e();
int sub_41bef1();
int sub_41bf07();
extern int g_4595a0;
extern int g_4595a8;

// FUNCTION 0x429BE3
int sub_429be3(void)
{
    if (!g_4595a8) {
        if (sub_41bf07(500, g_4595a0) == 1) {
            if ((unsigned)((unsigned)sub_41797e(2) % 100) <= 15) {
                g_4595a8 = 1;
                return 1;
            }
            sub_41bef1((int)&g_4595a0);
        }
        return 0;
    }
    return 1;
}
