#include <windows.h>

// SYMBOL 0x408D79 sub_408d79
// SYMBOL 0x408DD7 sub_408dd7
// SYMBOL 0x40938D sub_40938d
// SYMBOL 0x423BD0 sub_423bd0
// SYMBOL 0x423C3E sub_423c3e
// SYMBOL 0x424C2C sub_424c2c
// SYMBOL 0x45A218 g_45a218
// SYMBOL 0x45B288 g_45b288

int sub_408d79();
int sub_408dd7();
int sub_40938d();
int sub_423bd0();
int sub_423c3e();
int sub_424c2c();
extern int g_45a218;
extern int g_45b288;

// FUNCTION 0x408D31
int sub_408d31(void)
{
    if (!g_45a218 || !g_45b288) {
        return;
    }
    sub_423bd0();
    sub_408d79();
    sub_408dd7();
    sub_40938d();
    sub_423c3e();
    sub_424c2c();
}
