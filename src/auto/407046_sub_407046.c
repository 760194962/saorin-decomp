#include <windows.h>

// SYMBOL 0x401F50 path_set_ext
// SYMBOL 0x4070F9 sub_4070f9
// SYMBOL 0x409F95 sub_409f95
// SYMBOL 0x40FB42 sub_40fb42
// SYMBOL 0x4201AC str_copy
// SYMBOL 0x423610 sub_423610
// SYMBOL 0x45C930 g_45c930
// SYMBOL 0x45C940 g_45c940
// SYMBOL 0x45C944 g_45c944

int path_set_ext();
int sub_4070f9();
int sub_409f95();
int sub_40fb42();
int str_copy();
int sub_423610();
extern int g_45c930;
extern int g_45c940[];
extern int g_45c944[];

// FUNCTION 0x407046
int sub_407046(int a1, int a2, int a3)
{
    int p[13];

    if (a3 < 30) {
        sub_4070f9(a3);
        sub_423610(a1, a2, 1, a3 * 36 + (int)&g_45c930 + 16);
        if (g_45c940[a3 * 9]) {
            g_45c944[a3 * 9] = GlobalLock(g_45c940[a3 * 9]);
            str_copy((int)p, a2);
            path_set_ext((int)p, "c16");
            sub_40fb42(a1, (int)p);
        }
    }
    sub_409f95();
}
