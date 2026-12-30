/* Opens MAX_DATA.PAK and reads its directory */
#include "match.h"

extern char    g_pak_magic[];
extern char    g_pak_name[], g_game_dir[];
void    str_format(char *out, char *fmt, ...);
extern BYTE    g_pak_key[];
extern WORD    g_pak_count;
void    game_exit(char *msg);
extern HGLOBAL g_font;
HGLOBAL mem_alloc(DWORD size, char *tag);

// FUNCTION 0x40E250
int font_load(void)
{
    extern int q_1;
    OFSTRUCT of;
    extern int q_6,q_5,q_4,q_3,q_2;
    BYTE *p;
    char path[256];
    extern int q_8,q_7;
    short i;
    HFILE f;
    extern int q_9;
    int size;
    extern int q_10;
    char msg[80];

    str_format(path, "%s\\%s", g_game_dir, g_pak_name);
    f = OpenFile(path, &of, OF_READ);
    if (f == HFILE_ERROR) {
        str_format(msg, "\203t\203@\203C\203\213\202\252\212J\202\257\202\334\202\271\202\361 : %s", g_pak_name);  /* ファイルが開けません */
        game_exit(msg);
        return 0;
    }
    _lread(f, msg, 8);
    for (i = 0; i < 8; i++) {
        if (msg[i] != g_pak_magic[i]) {
            str_format(msg, "\203t\203@\203C\203\213\202\252\210\341\202\242\202\334\202\267 : %s", g_pak_name);  /* ファイルが違います */
            game_exit(msg);
            return 0;
        }
    }
    _lread(f, &g_pak_count, 2);
    size = g_pak_count * 24;
    g_font = mem_alloc(size, "PACK FILE INDEX");
    if (!g_font) {
        _lclose(f);
        str_format(msg, "\203\201\203\202\203\212\225s\221\253\202\305\202\267 : %s", g_pak_name);  /* メモリ不足です */
        game_exit(msg);
        return 0;
    }
    p = GlobalLock(g_font);
    _llseek(f, -size, 2);
    _lread(f, p, size);
    _lclose(f);
    for (i = 0; i < size; i++)
        p[i] -= g_pak_key[i % 11];
    for (i = 0; g_pak_count > i; i++)
        p[i * 24 + 11] = 0;
    mem_unlock(g_font);
    return 1;
}
