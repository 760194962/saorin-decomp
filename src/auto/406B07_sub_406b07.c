// フォントリスト用のメモリの確保に失敗しました。
// フォントリスト用のメモリの確保に失敗しました。
#include <windows.h>

// SYMBOL 0x4201AC str_copy
// SYMBOL 0x459EBC g_459ebc

int str_copy();
extern int g_459ebc;

// FUNCTION 0x406B07
int __stdcall sub_406b07(int a1, int a2, int a3, int a4)
{
    int p;
    int a;
    int b;

    if (a3 & 4 && (*(unsigned char *)(a1 + 23) == 128 && *(unsigned char *)(a1 + 28) != 64)) {
        a = a4;
        if (!GlobalReAlloc(*(int *)a, (*(int *)(a + 4) + 1) * 32, 2)) {
            MessageBoxA(g_459ebc, "\x83t\x83H\x83\x93\x83g\x83\x8a\x83X\x83g\x97p\x82\xcc\x83\x81\x83\x82\x83\x8a\x82\xcc\x8am\x95\xdb\x82\xc9\x8e\xb8\x94s\x82\xb5\x82\xdc\x82\xb5\x82\xbd\x81" "B", "ERR2", 0);
            return 0;
        }
        p = GlobalLock(*(int *)a);
        b = *(int *)(a + 4) * 32 + p;
        str_copy(b, a1 + 28);
        GlobalUnlock(*(int *)a);
        (*(int *)(a + 4))++;
    }
    return 1;
}
