#include <windows.h>

// SYMBOL 0x404132 sub_404132
// SYMBOL 0x42890E sub_42890e
// SYMBOL 0x45AB74 g_45ab74

int sub_404132();
int sub_42890e();
extern int g_45ab74;

// FUNCTION 0x4041C9
int sub_4041c9(void)
{
    if (g_45ab74 == 9) {
        return;
    }
    sub_42890e(0);
    sub_404132();
}
