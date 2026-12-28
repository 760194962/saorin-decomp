// フォントリスト用のメモリの確保に失敗しました。
// フォントリスト用のメモリの確保に失敗しました。
// ＦＡ ぽぽる
// ＦＡ ぽぽる
#include <windows.h>

// SYMBOL 0x406B07 sub_406b07
// SYMBOL 0x42AA00 strcmp
// SYMBOL 0x459EBC g_459ebc
// SYMBOL 0x45A710 g_text_dc

int __stdcall sub_406b07();
int strcmp();
extern int g_459ebc;
extern int g_text_dc;

// FUNCTION 0x406A19
int sub_406a19(void)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;

    d = 0;
    e = GlobalAlloc(8258, 1);
    if (!e) {
        MessageBoxA(g_459ebc, "\x83t\x83H\x83\x93\x83g\x83\x8a\x83X\x83g\x97p\x82\xcc\x83\x81\x83\x82\x83\x8a\x82\xcc\x8am\x95\xdb\x82\xc9\x8e\xb8\x94s\x82\xb5\x82\xdc\x82\xb5\x82\xbd\x81" "B", "ERR1", 0);
        return 0;
    }
    a = sub_406b07;
    EnumFontFamiliesA(g_text_dc, 0, a, (int)&e);
    b = 0;
    if (d > 0) {
        p = GlobalLock(e);
        for (c = 0; d > c; c++) {
            if (!strcmp(p, "\x82" "e\x82` \x82\xdb\x82\xdb\x82\xe9")) {
                b = 1;
                break;
            }
            p += 32;
        }
        GlobalUnlock(e);
    }
    GlobalFree(e);
    return b;
}
