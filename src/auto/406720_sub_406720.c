#include <windows.h>

// SYMBOL 0x40A7F9 sub_40a7f9
// SYMBOL 0x41797E sub_41797e
// SYMBOL 0x45AB74 g_45ab74

int sub_40a7f9();
int sub_41797e();
extern int g_45ab74;

// FUNCTION 0x406720
int sub_406720(void)
{
    g_45ab74 = 8;
    sub_41797e(1);
    sub_40a7f9();
}
