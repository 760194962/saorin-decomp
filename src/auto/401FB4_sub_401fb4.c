// [%s] ファイルが存在しません
// ﾌｧｲﾙﾒｯｾｰｼﾞ
// [%s] 上書きしますがよろしいですか？
// ﾌｧｲﾙﾒｯｾｰｼﾞ
// [%s] ファイルが作成できません。
// ﾌｧｲﾙﾒｯｾｰｼﾞ
#include <windows.h>

// SYMBOL 0x41F7D0 str_printf
// SYMBOL 0x459EBC g_459ebc
// SYMBOL 0x45A780 g_45a780

int str_printf();
extern int g_459ebc;
extern int g_45a780;

// FUNCTION 0x401FB4
int sub_401fb4(int a1, int a2, int a3)
{
    int p[34];
    int a;

    if (!a2) {
        a = OpenFile(a1, (int)p, 0);
        if (a != -1) {
            _lclose(a);
            return 1;
        } else {
            str_printf((int)&g_45a780, "[%s]\n\x83t\x83@\x83" "C\x83\x8b\x82\xaa\x91\xb6\x8d\xdd\x82\xb5\x82\xdc\x82\xb9\x82\xf1", a1);
            MessageBoxA(g_459ebc, (int)&g_45a780, "\xcc\xa7\xb2\xd9\xd2\xaf\xbe\xb0\xbc\xde", 0);
            return 0;
        }
        return;
    }
    a = OpenFile(a1, (int)p, 1);
    if (a != -1) {
        _lclose(a);
        if (!a3) {
            str_printf((int)&g_45a780, "[%s]\n\x8f\xe3\x8f\x91\x82\xab\x82\xb5\x82\xdc\x82\xb7\x82\xaa\x82\xe6\x82\xeb\x82\xb5\x82\xa2\x82\xc5\x82\xb7\x82\xa9\x81H", a1);
            if (MessageBoxA(g_459ebc, (int)&g_45a780, "\xcc\xa7\xb2\xd9\xd2\xaf\xbe\xb0\xbc\xde", 1) == 1) {
                return 1;
            } else {
                return 0;
            }
        } else {
            return 1;
        }
        return;
    }
    a = OpenFile(a1, (int)p, 4096);
    if (a != -1) {
        return 1;
    } else {
        str_printf((int)&g_45a780, "[%s]\n\x83t\x83@\x83" "C\x83\x8b\x82\xaa\x8d\xec\x90\xac\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\x81" "B", a1);
        MessageBoxA(g_459ebc, (int)&g_45a780, "\xcc\xa7\xb2\xd9\xd2\xaf\xbe\xb0\xbc\xde", 0);
        return 0;
    }
}
