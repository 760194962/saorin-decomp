#include <windows.h>

// SYMBOL 0x4595C0 g_4595c0
// SYMBOL 0x4595C8 g_4595c8
// SYMBOL 0x4595CC g_4595cc
// SYMBOL 0x4595D0 g_4595d0

extern int g_4595c0;
extern int g_4595c8;
extern int g_4595cc;
extern int g_4595d0;

// FUNCTION 0x42A5EE
int sub_42a5ee(int a1, int a2)
{
    switch (a1) {
    case 0:
        break;
    case 1:
        g_4595cc = 0;
        break;
    case 2:
        g_4595cc = 1;
        break;
    case 3:
        g_4595cc = 2;
        break;
    }
    if (!a2) {
        g_4595c0 = 0;
        g_4595c8 = 0;
    } else {
        g_4595c0 = 1;
    }
    if (a1) {
        g_4595d0 = 0;
    }
}
