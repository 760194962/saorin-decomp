// フォントリスト用のメモリの確保に失敗しました。
// フォントリスト用のメモリの確保に失敗しました。
#include <windows.h>

// SYMBOL 0x40684E sub_40684e
// SYMBOL 0x406B07 sub_406b07
// SYMBOL 0x4563B0 g_4563b0
// SYMBOL 0x4563B4 g_4563b4
// SYMBOL 0x459EBC g_459ebc
// SYMBOL 0x45A710 g_text_dc
// SYMBOL 0x45AAD8 g_45aad8

int __stdcall sub_40684e();
int __stdcall sub_406b07();
extern int g_4563b0;
extern int g_4563b4;
extern int g_459ebc;
extern int g_text_dc;
extern int g_45aad8;

// FUNCTION 0x406792
int sub_406792(void)
{
    int p;
    int a;
    int b;

    a = 0;
    b = GlobalAlloc(8258, 1);
    if (!b) {
        return MessageBoxA(g_459ebc, "\x83t\x83H\x83\x93\x83g\x83\x8a\x83X\x83g\x97p\x82\xcc\x83\x81\x83\x82\x83\x8a\x82\xcc\x8am\x95\xdb\x82\xc9\x8e\xb8\x94s\x82\xb5\x82\xdc\x82\xb5\x82\xbd\x81" "B", "ERR1", 0);
    }
    p = sub_406b07;
    EnumFontFamiliesA(g_text_dc, 0, p, (int)&b);
    if (a > 0) {
        g_4563b0 = GlobalLock(b);
        g_4563b4 = a;
        DialogBoxParamA(g_45aad8, 200, g_459ebc, sub_40684e, 0);
        GlobalUnlock(b);
    }
    GlobalFree(b);
}
