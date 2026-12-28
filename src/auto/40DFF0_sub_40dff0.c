#include <windows.h>

// SYMBOL 0x407CF7 sub_407cf7
// SYMBOL 0x4126F6 sub_4126f6
// SYMBOL 0x416DE0 sub_416de0
// SYMBOL 0x416F38 sub_416f38
// SYMBOL 0x417004 sub_417004
// SYMBOL 0x4170CA sub_4170ca
// SYMBOL 0x41728F sub_41728f
// SYMBOL 0x42248F sub_42248f
// SYMBOL 0x42269D sub_42269d
// SYMBOL 0x423BD0 sub_423bd0
// SYMBOL 0x423C3E sub_423c3e
// SYMBOL 0x424C2C sub_424c2c
// SYMBOL 0x42A370 sub_42a370
// SYMBOL 0x45A25C g_45a25c
// SYMBOL 0x45A29C g_45a29c
// SYMBOL 0x45A6E4 g_45a6e4
// SYMBOL 0x45A720 g_45a720
// SYMBOL 0x45A770 g_45a770
// SYMBOL 0x45AA90 g_45aa90
// SYMBOL 0x45AAFC g_45aafc
// SYMBOL 0x45ACA4 g_45aca4
// SYMBOL 0x45ACA8 g_45aca8

int sub_407cf7();
int sub_4126f6();
int sub_416de0();
int sub_416f38();
int sub_417004();
int sub_4170ca();
int sub_41728f();
int sub_42248f();
int sub_42269d();
int sub_423bd0();
int sub_423c3e();
int sub_424c2c();
int sub_42a370();
extern int g_45a25c;
extern int g_45a29c;
extern int g_45a6e4;
extern int g_45a720;
extern int g_45a770;
extern int g_45aa90;
extern int g_45aafc;
extern int g_45aca4;
extern int g_45aca8;

// FUNCTION 0x40DFF0
int sub_40dff0(void)
{
    if (!g_45aca8 || (!g_45aafc || (!g_45a770 || !g_45aa90))) {
        return;
    }
    sub_423bd0();
    sub_4126f6(0, 0, 0, 0, g_45aca8, g_45aafc, 0);
    sub_416de0();
    sub_416f38();
    sub_42a370();
    sub_42269d();
    sub_42248f();
    sub_4170ca(g_45a720);
    sub_41728f(g_45a6e4);
    sub_417004(g_45a25c, g_45aca4);
    sub_423c3e();
    sub_424c2c();
    if (g_45a29c == 1) {
        g_45a29c = 0;
        sub_407cf7();
        g_45a29c = 0;
    }
}
