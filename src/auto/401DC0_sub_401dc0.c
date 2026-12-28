// [%s] 拡張子を [%s] にして下さい。
// ﾌｧｲﾙﾒｯｾｰｼﾞ
// [%s] 拡張子を [%s] にして下さい。
// ﾌｧｲﾙﾒｯｾｰｼﾞ
// [%s] 拡張子を [%s] にして下さい。
// ﾌｧｲﾙﾒｯｾｰｼﾞ
// [%s] 拡張子を [%s] にして下さい。
// ﾌｧｲﾙﾒｯｾｰｼﾞ
#include <windows.h>

// SYMBOL 0x41F7D0 str_printf
// SYMBOL 0x42012D sub_42012d
// SYMBOL 0x459EBC g_459ebc
// SYMBOL 0x45A780 g_45a780

int str_printf();
int sub_42012d();
extern int g_459ebc;
extern int g_45a780;

// FUNCTION 0x401DC0
int sub_401dc0(int a1, int a2)
{
    char p;
    char a;
    int c;
    int b;
    int d;

    d = a1;
    c = 0;
    while (1) {
        if (*(char *)(c + a1) == 46) {
            c++;
            break;
        }
        if (!*(char *)(c + a1)) {
            return 2;
        }
        c++;
    }
    a1 += c;
    b = sub_42012d(a1);
    if (sub_42012d(a2) != b) {
        str_printf((int)&g_45a780, "[%s]\n\x8ag\x92\xa3\x8eq\x82\xf0 [%s] \x82\xc9\x82\xb5\x82\xc4\x89\xba\x82\xb3\x82\xa2\x81" "B", d, a2);
        MessageBoxA(g_459ebc, (int)&g_45a780, "\xcc\xa7\xb2\xd9\xd2\xaf\xbe\xb0\xbc\xde", 0);
        return 0;
    }
    for (c = 0; b > c; c++) {
        p = *(char *)(c + a1);
        a = *(char *)(c + a2);
        if (p >= 97 && p <= 122) {
            p = p - 32;
        }
        if (a >= 97 && a <= 122) {
            a = a - 32;
        }
        if (a != p) {
            str_printf((int)&g_45a780, "[%s]\n\x8ag\x92\xa3\x8eq\x82\xf0 [%s] \x82\xc9\x82\xb5\x82\xc4\x89\xba\x82\xb3\x82\xa2\x81" "B", d, a2);
            MessageBoxA(g_459ebc, (int)&g_45a780, "\xcc\xa7\xb2\xd9\xd2\xaf\xbe\xb0\xbc\xde", 0);
            return 0;
        }
    }
    return 1;
}
