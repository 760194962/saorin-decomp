#include <windows.h>

// SYMBOL 0x423C3E sub_423c3e
// SYMBOL 0x424C2C sub_424c2c
// SYMBOL 0x425B30 sub_425b30

int sub_423c3e();
int sub_424c2c();
int sub_425b30();

// FUNCTION 0x4274D0
int sub_4274d0(void)
{
    if (sub_425b30(17)) {
        sub_423c3e();
        sub_424c2c();
        sub_423c3e();
        Sleep(10);
        if (sub_425b30(16)) {
            Sleep(90);
            if (sub_425b30(18)) {
                Sleep(990);
            }
        }
    }
}
