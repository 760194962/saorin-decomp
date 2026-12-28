#include <windows.h>

// SYMBOL 0x4070F9 sub_4070f9
// SYMBOL 0x40CF3F sub_40cf3f
// SYMBOL 0x40CF6D sub_40cf6d
// SYMBOL 0x40D006 sub_40d006
// SYMBOL 0x45AB74 g_45ab74

int sub_4070f9();
int sub_40cf3f();
int sub_40cf6d();
int sub_40d006();
extern int g_45ab74;

// FUNCTION 0x40CC22
int sub_40cc22(int a1)
{
    g_45ab74 = 11;
    switch (a1) {
    case 0:
        sub_40cf3f();
        sub_40d006(1);
        sub_40d006(2);
        sub_40d006(3);
        sub_40d006(4);
        sub_40cf6d();
        break;
    case 1:
        sub_40cf3f();
        sub_40d006(6);
        sub_40d006(7);
        sub_40d006(8);
        sub_40d006(9);
        sub_40cf6d();
        break;
    case 2:
        sub_40cf3f();
        sub_40d006(11);
        sub_40d006(12);
        sub_40d006(13);
        sub_40d006(14);
        sub_40cf6d();
        break;
    case 3:
        sub_40cf3f();
        sub_40d006(16);
        sub_40d006(17);
        sub_40d006(18);
        sub_40d006(19);
        sub_40cf6d();
        break;
    }
    sub_4070f9(0);
    g_45ab74 = 10;
}
