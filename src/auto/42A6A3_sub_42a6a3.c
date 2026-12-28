#include <windows.h>

// SYMBOL 0x41797E sub_41797e
// SYMBOL 0x41BEF1 sub_41bef1
// SYMBOL 0x41BF07 sub_41bf07
// SYMBOL 0x4595BC g_4595bc
// SYMBOL 0x4595C4 g_4595c4

int sub_41797e();
int sub_41bef1();
int sub_41bf07();
extern int g_4595bc;
extern int g_4595c4;

// FUNCTION 0x42A6A3
int sub_42a6a3(void)
{
    if (!g_4595c4) {
        if (sub_41bf07(500, g_4595bc) == 1) {
            if ((unsigned)((unsigned)sub_41797e(2) % 100) <= 15) {
                g_4595c4 = 1;
                return 1;
            }
            sub_41bef1((int)&g_4595bc);
        }
        return 0;
    }
    return 1;
}
