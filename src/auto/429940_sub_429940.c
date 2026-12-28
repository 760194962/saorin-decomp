#include <windows.h>

// SYMBOL 0x41342A sub_41342a
// SYMBOL 0x453980 g_453980
// SYMBOL 0x453998 g_453998
// SYMBOL 0x4595A4 g_4595a4
// SYMBOL 0x4595A8 g_4595a8
// SYMBOL 0x4595AC g_4595ac
// SYMBOL 0x4595B0 g_4595b0
// SYMBOL 0x4595B4 g_4595b4
// SYMBOL 0x45A204 g_45a204
// SYMBOL 0x45A264 g_45a264
// SYMBOL 0x45AAF4 g_45aaf4

int sub_41342a();
extern int g_453980[];
extern int g_453998[];
extern int g_4595a4;
extern int g_4595a8;
extern int g_4595ac;
extern int g_4595b0;
extern int g_4595b4;
extern int g_45a204;
extern int g_45a264;
extern int g_45aaf4;

// FUNCTION 0x429940
int sub_429940(void)
{
    int p;
    int a;
    int b;

    p = g_45a264;
    if ((unsigned)*(int *)p > 4) {
        a = *(int *)(p + 20);
        b = (unsigned)a / 2 * 2 + g_45a264;
        sub_41342a(496, 176, b, 0, 0, g_45aaf4, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
    switch (g_4595b0) {
    case 0:
        if (g_4595b4 >= 6) {
            g_4595b4 = 0;
            g_4595a8 = 0;
        }
        if ((unsigned)g_453980[g_4595b4] < *(int *)p) {
            a = *(int *)(p + g_453980[g_4595b4] * 4 + 4);
            b = (unsigned)a / 2 * 2 + g_45a264;
            sub_41342a(496, 176, b, 0, 0, g_45aaf4, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
        }
        break;
    }
    switch (g_4595b0) {
    case 0:
        if (g_4595ac >= 41) {
            g_4595ac = 0;
        }
        if ((unsigned)g_453998[g_4595ac] < *(int *)p) {
            a = *(int *)(p + g_453998[g_4595ac] * 4 + 4);
            b = (unsigned)a / 2 * 2 + g_45a264;
            sub_41342a(496, 176, b, 0, 0, g_45aaf4, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
        }
        break;
    }
    if (g_4595a8 == 1) {
        g_4595b4++;
    }
    if (!g_45a204 && g_4595a4 == 1) {
        g_4595ac++;
    }
}
