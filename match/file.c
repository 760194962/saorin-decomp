#include <windows.h>

void str_printf(char *dst, char *format, ...);
int str_size();

extern int g_hwnd;
extern int g_msg;

// [%s] 拡張子を [%s] にして下さい。
// ﾌｧｲﾙﾒｯｾｰｼﾞ
// [%s] 拡張子を [%s] にして下さい。
// ﾌｧｲﾙﾒｯｾｰｼﾞ
// [%s] 拡張子を [%s] にして下さい。
// ﾌｧｲﾙﾒｯｾｰｼﾞ
// [%s] 拡張子を [%s] にして下さい。
// ﾌｧｲﾙﾒｯｾｰｼﾞ
// FUNCTION 0x401DC0
int file_check_ext(int a1, int a2)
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
    b = str_size(a1);
    if (str_size(a2) != b) {
        str_printf((int)&g_msg, "[%s]\n\x8ag\x92\xa3\x8eq\x82\xf0 [%s] \x82\xc9\x82\xb5\x82\xc4\x89\xba\x82\xb3\x82\xa2\x81" "B", d, a2);
        MessageBoxA(g_hwnd, (int)&g_msg, "\xcc\xa7\xb2\xd9\xd2\xaf\xbe\xb0\xbc\xde", 0);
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
            str_printf((int)&g_msg, "[%s]\n\x8ag\x92\xa3\x8eq\x82\xf0 [%s] \x82\xc9\x82\xb5\x82\xc4\x89\xba\x82\xb3\x82\xa2\x81" "B", d, a2);
            MessageBoxA(g_hwnd, (int)&g_msg, "\xcc\xa7\xb2\xd9\xd2\xaf\xbe\xb0\xbc\xde", 0);
            return 0;
        }
    }
    return 1;
}

// FUNCTION 0x401F50
void path_set_ext(char *path, char *ext)
{
    int i;

    i = 0;
    while (1) {
        if (path[i] == '.')
            break;
        if (path[i] == 0)
            break;
        i++;
    }
    str_printf(path + i, ".%s", ext);
}

// [%s] ファイルが存在しません
// ﾌｧｲﾙﾒｯｾｰｼﾞ
// [%s] 上書きしますがよろしいですか？
// ﾌｧｲﾙﾒｯｾｰｼﾞ
// [%s] ファイルが作成できません。
// ﾌｧｲﾙﾒｯｾｰｼﾞ
// FUNCTION 0x401FB4
int file_ask(int a1, int a2, int a3)
{
    int p[34];
    int a;

    if (!a2) {
        a = OpenFile(a1, (int)p, 0);
        if (a != -1) {
            _lclose(a);
            return 1;
        } else {
            str_printf((int)&g_msg, "[%s]\n\x83t\x83@\x83" "C\x83\x8b\x82\xaa\x91\xb6\x8d\xdd\x82\xb5\x82\xdc\x82\xb9\x82\xf1", a1);
            MessageBoxA(g_hwnd, (int)&g_msg, "\xcc\xa7\xb2\xd9\xd2\xaf\xbe\xb0\xbc\xde", 0);
            return 0;
        }
        return;
    }
    a = OpenFile(a1, (int)p, 1);
    if (a != -1) {
        _lclose(a);
        if (!a3) {
            str_printf((int)&g_msg, "[%s]\n\x8f\xe3\x8f\x91\x82\xab\x82\xb5\x82\xdc\x82\xb7\x82\xaa\x82\xe6\x82\xeb\x82\xb5\x82\xa2\x82\xc5\x82\xb7\x82\xa9\x81H", a1);
            if (MessageBoxA(g_hwnd, (int)&g_msg, "\xcc\xa7\xb2\xd9\xd2\xaf\xbe\xb0\xbc\xde", 1) == 1) {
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
        str_printf((int)&g_msg, "[%s]\n\x83t\x83@\x83" "C\x83\x8b\x82\xaa\x8d\xec\x90\xac\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\x81" "B", a1);
        MessageBoxA(g_hwnd, (int)&g_msg, "\xcc\xa7\xb2\xd9\xd2\xaf\xbe\xb0\xbc\xde", 0);
        return 0;
    }
}

// FUNCTION 0x402156
void file_create(char *name)
{
    OFSTRUCT of;

    OpenFile(name, &of, OF_CREATE);
}

// FUNCTION 0x40217D
void file_delete(char *name)
{
    OFSTRUCT of;

    OpenFile(name, &of, OF_DELETE);
}

// FUNCTION 0x4021A4
int file_load_ask(int a1, int a2)
{
    int p;
    int a;
    int b[34];
    int c;
    int d;

    c = 0;
    a = 0;
    if (file_ask(a1, 0, 0) == 1) {
        d = OpenFile(a1, (int)b, 0);
        if (d != -1) {
            a = _llseek(d, 0, 2);
            _llseek(d, 0, 0);
            c = GlobalAlloc(8258, a + 15);
            p = GlobalLock(c);
            _lread(d, p, a);
            _lclose(d);
            GlobalUnlock(c);
        }
    }
    *(int *)a2 = c;
    return a;
}

// FUNCTION 0x402294
int file_load(int a1, int a2)
{
    int p;
    int a;
    int b[34];
    int c;
    int d;

    c = 0;
    a = 0;
    d = OpenFile(a1, (int)b, 0);
    if (d != -1) {
        a = _llseek(d, 0, 2);
        _llseek(d, 0, 0);
        c = GlobalAlloc(8258, a + 15);
        p = GlobalLock(c);
        _lread(d, p, a);
        _lclose(d);
        GlobalUnlock(c);
    }
    *(int *)a2 = c;
    return a;
}

// FUNCTION 0x40236B
int file_save(int a1, int a2, int a3, int a4)
{
    int p[34];
    int a;

    if (file_ask(a1, 1, a4) == 1) {
        a = OpenFile(a1, (int)p, 4097);
        if (a != -1) {
            _lwrite(a, a2, a3);
            _lclose(a);
            return 1;
        }
    }
    return 0;
}

// FUNCTION 0x4023F3
int file_append(int a1, int a2, int a3, int a4)
{
    int p[34];
    int a;

    if (file_ask(a1, 1, a4) == 1) {
        a = OpenFile(a1, (int)p, 1);
        if (a != -1) {
            _llseek(a, 0, 2);
            _lwrite(a, a2, a3);
            _lclose(a);
            return 1;
        }
    }
    return 0;
}

// FUNCTION 0x402489
int file_size(char *name)
{
    int      size = -1;
    OFSTRUCT of;
    HFILE    file;

    file = OpenFile(name, &of, OF_READ);
    if (file != HFILE_ERROR) {
        size = _llseek(file, 0, 2);
        _lclose(file);
    }
    return size;
}
