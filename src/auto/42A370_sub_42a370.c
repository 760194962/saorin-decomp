#include <windows.h>

// SYMBOL 0x41342A sub_41342a
// SYMBOL 0x453B50 g_453b50
// SYMBOL 0x453B70 g_453b70
// SYMBOL 0x453BD0 g_453bd0
// SYMBOL 0x4595C0 g_4595c0
// SYMBOL 0x4595C4 g_4595c4
// SYMBOL 0x4595C8 g_4595c8
// SYMBOL 0x4595CC g_4595cc
// SYMBOL 0x4595D0 g_4595d0
// SYMBOL 0x45A770 g_45a770
// SYMBOL 0x45AA90 g_45aa90

int sub_41342a();
extern int g_453b50[];
extern int g_453b70[];
extern int g_453bd0[];
extern int g_4595c0;
extern int g_4595c4;
extern int g_4595c8;
extern int g_4595cc;
extern int g_4595d0;
extern int g_45a770;
extern int g_45aa90;

// FUNCTION 0x42A370
int sub_42a370(void)
{
    int a;
    int b;
    int c;
    int p;

    p = g_45a770;
    if ((unsigned)*(int *)p > 44) {
        a = *(int *)(p + 180);
        b = (unsigned)a / 2 * 2 + g_45a770;
        sub_41342a(448, 128, b, 0, 0, g_45aa90, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
    switch (g_4595cc) {
    case 0:
        if (g_4595d0 >= 7) {
            g_4595d0 = 0;
            g_4595c4 = 0;
        }
        c = g_453b50[g_4595d0];
        break;
    case 1:
        c = 50;
        break;
    case 2:
        c = 51;
        break;
    }
    if ((unsigned)*(int *)p > c) {
        a = *(int *)(p + c * 4 + 4);
        b = (unsigned)a / 2 * 2 + g_45a770;
        sub_41342a(448, 128, b, 0, 0, g_45aa90, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
    switch (g_4595cc) {
    case 0:
        if (g_4595c8 >= 24) {
            g_4595c8 = 0;
        }
        c = g_453b70[g_4595c8];
        break;
    case 1:
        if (g_4595c8 >= 22) {
            g_4595c8 = 0;
        }
        c = g_453bd0[g_4595c8];
        break;
    case 2:
        c = 10000;
        break;
    }
    if ((unsigned)*(int *)p > c) {
        a = *(int *)(p + c * 4 + 4);
        b = (unsigned)a / 2 * 2 + g_45a770;
        sub_41342a(448, 128, b, 0, 0, g_45aa90, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
    if (g_4595c4 == 1) {
        g_4595d0++;
    }
    if (g_4595c0 == 1) {
        g_4595c8++;
    }
}
