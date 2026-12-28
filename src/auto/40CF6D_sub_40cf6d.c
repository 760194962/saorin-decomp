#include <windows.h>

// SYMBOL 0x409820 sub_409820
// SYMBOL 0x4098CC sub_4098cc
// SYMBOL 0x40A770 sub_40a770
// SYMBOL 0x41B648 sub_41b648

int sub_409820();
int sub_4098cc();
int sub_40a770();
int sub_41b648();

// FUNCTION 0x40CF6D
int sub_40cf6d(void)
{
    sub_41b648();
    sub_4098cc(0);
    sub_40a770();
    sub_409820(1);
}
