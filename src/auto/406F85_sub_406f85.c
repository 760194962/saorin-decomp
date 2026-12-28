#include <windows.h>

// SYMBOL 0x401F50 path_set_ext
// SYMBOL 0x401FB4 sub_401fb4
// SYMBOL 0x4021A4 sub_4021a4
// SYMBOL 0x4070F9 sub_4070f9
// SYMBOL 0x409F95 sub_409f95
// SYMBOL 0x40FA8A sub_40fa8a
// SYMBOL 0x4201AC str_copy
// SYMBOL 0x45C930 g_45c930
// SYMBOL 0x45C940 g_45c940
// SYMBOL 0x45C944 g_45c944

int path_set_ext();
int sub_401fb4();
int sub_4021a4();
int sub_4070f9();
int sub_409f95();
int sub_40fa8a();
int str_copy();
extern int g_45c930;
extern int g_45c940[];
extern int g_45c944[];

// FUNCTION 0x406F85
int sub_406f85(int a1, int a2)
{
    int p[13];

    if (a2 < 30 && sub_401fb4(a1, 0, 0)) {
        sub_4070f9(a2);
        sub_4021a4(a1, a2 * 36 + (int)&g_45c930 + 16);
        if (g_45c940[a2 * 9]) {
            g_45c944[a2 * 9] = GlobalLock(g_45c940[a2 * 9]);
            str_copy((int)p, a1);
            path_set_ext((int)p, "c16");
            sub_40fa8a((int)p);
        }
    }
    sub_409f95();
}
