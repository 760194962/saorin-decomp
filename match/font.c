#include <windows.h>

extern int pad0;     // moves the symbols that follow in the compiler's memory

// SYMBOL 0x42AA00 strcmp

void str_copy(char *dst, char *src);
int strcmp();
int font_create(int a1, int a2, int a3, int a4);
int __stdcall font_dialog_proc(int a1, int a2, int a3, int a4);
int __stdcall font_enum_proc(int a1, int a2, int a3, int a4);

extern char g_font_name[32];
extern int g_font_changed;
extern int g_font_list;
extern int g_font_count;
extern int g_hwnd;
extern HDC g_text_dc;
extern int g_instance;
extern int g_font_size;
extern int g_font_selected;
extern HGDIOBJ g_font_old;

// FUNCTION 0x406750
void font_set_name(char *name)
{
    str_copy(g_font_name, name);
    g_font_changed = 1;
}

// FUNCTION 0x406776
void font_get_name(char *name)
{
    str_copy(name, g_font_name);
}

// フォントリスト用のメモリの確保に失敗しました。
// フォントリスト用のメモリの確保に失敗しました。
// FUNCTION 0x406792
int font_choose(void)
{
    int p;
    int a;
    int b;

    a = 0;
    b = GlobalAlloc(8258, 1);
    if (!b) {
        return MessageBoxA(g_hwnd, "\x83t\x83H\x83\x93\x83g\x83\x8a\x83X\x83g\x97p\x82\xcc\x83\x81\x83\x82\x83\x8a\x82\xcc\x8am\x95\xdb\x82\xc9\x8e\xb8\x94s\x82\xb5\x82\xdc\x82\xb5\x82\xbd\x81" "B", "ERR1", 0);
    }
    p = font_enum_proc;
    EnumFontFamiliesA(g_text_dc, 0, p, (int)&b);
    if (a > 0) {
        g_font_list = GlobalLock(b);
        g_font_count = a;
        DialogBoxParamA(g_instance, 200, g_hwnd, font_dialog_proc, 0);
        GlobalUnlock(b);
    }
    GlobalFree(b);
}

extern int pad1, pad2, pad3, pad4, pad5, pad6, pad7;     // moves the symbols that follow in the compiler's memory
// ＦＡ ぽぽる
// ＦＡ ぽぽる
// FUNCTION 0x40684E
int __stdcall font_dialog_proc(int a1, int a2, int a3, int a4)
{
    int p;
    int a;
    int b;

    switch (a2) {
    case 272:
        p = g_font_list;
        for (a = 0; a < g_font_count; a++) {
            SendDlgItemMessageA(a1, 1000, 384, 0, p);
            p += 32;
        }
        break;
    case 273:
        switch (a3 & 65535) {
        case 2:
            EndDialog(a1, 0);
            break;
        case 1:
            b = SendDlgItemMessageA(a1, 1000, 392, 0, 0);
            p = g_font_list;
            p += b * 32;
            str_copy("\x82" "e\x82` \x82\xdb\x82\xdb\x82\xe9", p);
            g_font_changed = 1;
            EndDialog(a1, 1);
            break;
        case 1000:
            if ((unsigned short)((unsigned)a3 >> 16 & 65535) == 2) {
                b = SendDlgItemMessageA(a1, 1000, 392, 0, 0);
                p = g_font_list;
                p += b * 32;
                str_copy("\x82" "e\x82` \x82\xdb\x82\xdb\x82\xe9", p);
                g_font_changed = 1;
                EndDialog(a1, 1);
            }
            break;
        }
        break;
    case 16:
        EndDialog(a1, 0);
        return 1;
    }
    return 0;
}

// フォントリスト用のメモリの確保に失敗しました。
// フォントリスト用のメモリの確保に失敗しました。
// ＦＡ ぽぽる
// ＦＡ ぽぽる
// FUNCTION 0x406A19
int font_exists(void)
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
        MessageBoxA(g_hwnd, "\x83t\x83H\x83\x93\x83g\x83\x8a\x83X\x83g\x97p\x82\xcc\x83\x81\x83\x82\x83\x8a\x82\xcc\x8am\x95\xdb\x82\xc9\x8e\xb8\x94s\x82\xb5\x82\xdc\x82\xb5\x82\xbd\x81" "B", "ERR1", 0);
        return 0;
    }
    a = font_enum_proc;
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

// フォントリスト用のメモリの確保に失敗しました。
// フォントリスト用のメモリの確保に失敗しました。
// FUNCTION 0x406B07
int __stdcall font_enum_proc(int a1, int a2, int a3, int a4)
{
    int p;
    int a;
    int b;

    if (a3 & 4 && (*(unsigned char *)(a1 + 23) == 128 && *(unsigned char *)(a1 + 28) != 64)) {
        a = a4;
        if (!GlobalReAlloc(*(int *)a, (*(int *)(a + 4) + 1) * 32, 2)) {
            MessageBoxA(g_hwnd, "\x83t\x83H\x83\x93\x83g\x83\x8a\x83X\x83g\x97p\x82\xcc\x83\x81\x83\x82\x83\x8a\x82\xcc\x8am\x95\xdb\x82\xc9\x8e\xb8\x94s\x82\xb5\x82\xdc\x82\xb5\x82\xbd\x81" "B", "ERR2", 0);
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

// ＦＡ ぽぽる
// ＦＡ ぽぽる
// FUNCTION 0x406BD9
int font_set_size(int a1)
{
    if (g_font_size != a1 || g_font_changed == 1) {
        if (a1 > 60) {
            a1 = 60;
        }
        g_font_changed = 0;
        while (1) {
            if (!font_create("\x82" "e\x82` \x82\xdb\x82\xdb\x82\xe9", a1, 0, 400)) {
                return;
            }
            font_choose();
        }
    }
}

// FUNCTION 0x406C4A
int font_create(int a1, int a2, int a3, int a4)
{
    int p;
    int a;

    if (!font_exists()) {
        return 1;
    }
    a = CreateFontA(a2, a3, 0, 0, a4, 0, 0, 0, 1, 0, 0, 0, 0, a1);
    if (!g_font_selected) {
        g_font_old = SelectObject(g_text_dc, a);
        g_font_selected = 1;
    } else {
        p = SelectObject(g_text_dc, a);
        DeleteObject(p);
    }
    g_font_size = a2;
    return 0;
}

// FUNCTION 0x406CF9
void font_release(void)
{
    HGDIOBJ f;

    if (g_font_selected == 1) {
        f = SelectObject(g_text_dc, g_font_old);
        DeleteObject(f);
        g_font_selected = 0;
    }
}
