#include "match3.h"

// SYMBOL 0x415E04 ??_C@_0BE@CJPO@?$9D?$9B?$9D?$9C?$9D?$9K?$:Fs?$:B?$;L?$9C?E?$9C?$<H?5?3?5?$CFs?$AA@
// SYMBOL 0x415E18 ??_C@_0BK@HFMC@?$9Dt?$9D?$EA?$9DC?$9D?$9L?$9C?$;K?$9KJ?$9C?$;P?$9C?$>M?$9C?$<J?$9C?q?5?3?5?$CFs?$AA@
// SYMBOL 0x415E34 ??_C@_05KEJO@?$CFs?2?$CFs?$AA@

extern char g_game_dir[];

int     str_format(char *buf, char *fmt, ...);
void    game_exit(char *msg);
HGLOBAL mem_alloc(DWORD size, char *tag);
int     file_size(HFILE f);

#define ERR_OPEN  "\203t\203@\203C\203\213\202\252\212J\202\257\202\334\202\271\202\361 : %s"  /* ファイルが開けません : %s */
#define ERR_ALLOC "\203\201\203\202\203\212\225s\221\253\202\305\202\267 : %s"  /* メモリ不足です : %s */

// FUNCTION 0x40E080
HGLOBAL file_load(char *name, DWORD *size)
{
    char     buf[80], path[256];
    OFSTRUCT of;
    HFILE    f;
    HGLOBAL  h;
    void    *p;

    str_format(path, "%s\\%s", g_game_dir, name);
    f = OpenFile(path, &of, OF_READ);
    if (f == HFILE_ERROR) {
        str_format(buf, ERR_OPEN, name);
        game_exit(buf);
        return 0;
    }
    *size = file_size(f);
    h = mem_alloc(*size, name);
    if (!h) {
        _lclose(f);
        str_format(buf, ERR_ALLOC, name);
        game_exit(buf);
        return 0;
    }
    p = mem_lock(h);
    _lread(f, p, *size);
    _lclose(f);
    mem_unlock(h);
    return h;
}

// FUNCTION 0x40E180
int file_save(char *name, void *data, DWORD size)
{
    char     buf[80], path[256];
    OFSTRUCT of;
    HFILE    f;

    str_format(path, "%s\\%s", g_game_dir, name);
    f = OpenFile(path, &of, OF_CREATE);
    if (f == HFILE_ERROR) {
        str_format(buf, ERR_OPEN, name);
        game_exit(buf);
        return 0;
    }
    _lwrite(f, data, size);
    _lclose(f);
    return 1;
}

// FUNCTION 0x40E220
int file_size(HFILE f)
{
    int pos, end;

    pos = _llseek(f, 0, 1);
    end = _llseek(f, 0, 2);
    _llseek(f, pos, 0);
    return end;
}
