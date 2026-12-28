// フレームウィンドウの作成に失敗しました。
// フレームウィンドウの作成に失敗しました。
#include <windows.h>

// SYMBOL 0x41AB50 sub_41ab50
// SYMBOL 0x41ACDD sub_41acdd
// SYMBOL 0x459EBC g_459ebc
// SYMBOL 0x45A6D0 g_45a6d0
// SYMBOL 0x45AAD8 g_45aad8
// SYMBOL 0x45AB60 g_45ab60
// SYMBOL 0x45AB80 g_45ab80

int __stdcall sub_41ab50();
int sub_41acdd();
extern int g_459ebc;
extern int g_45a6d0;
extern int g_45aad8;
extern int g_45ab60;
extern int g_45ab80;

// FUNCTION 0x41AC1E
int __stdcall sub_41ac1e(int a1, int a2, int a3, int a4)
{
    int p[5];
    int a[2];

    g_45ab80 = 0;
    g_45ab60 = sub_41ab50;
    EnumWindows(g_45ab60, 0);
    if (g_45ab80 == 1) {
        SetForegroundWindow(g_45a6d0);
        return 0;
    }
    g_45aad8 = a1;
    if (!sub_41acdd()) {
        MessageBoxA(g_459ebc, "\x83t\x83\x8c\x81[\x83\x80\x83" "E\x83" "B\x83\x93\x83h\x83" "E\x82\xcc\x8d\xec\x90\xac\x82\xc9\x8e\xb8\x94s\x82\xb5\x82\xdc\x82\xb5\x82\xbd\x81" "B", "Error", 0);
        return 0;
    }
    while (GetMessageA((int)a, 0, 0, 0)) {
        TranslateMessage((int)a);
        DispatchMessageA((int)a);
    }
    return p[0];
}
