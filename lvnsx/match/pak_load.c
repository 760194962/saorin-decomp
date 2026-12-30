/* Files out of MAX_DATA.PAK, and the LEAFCODE picture decoder */
#include "match.h"

#define RING_SIZE 4113

typedef struct { BYTE r, g, b, f; } Pal;

typedef struct {            /* LEAFCODE picture */
    char  magic[8];
    BYTE  palette[24];
    short x0, y0, x1, y1;
    char  mode;
    BYTE  trans;
    BYTE  pad[2];
    int   size;
} LfgHeader;

typedef struct {
    char  name[12];
    DWORD offset, size, next;
} PakEntry;

#define ERR_OPEN    "\203t\203@\203C\203\213\202\252\212J\202\257\202\334\202\271\202\361 : %s"  /* ファイルが開けません : %s */
#define ERR_ALLOC   "\203\201\203\202\203\212\225s\221\253\202\305\202\267 : %s"  /* メモリ不足です : %s */
#define ERR_MISSING "\203t\203@\203C\203\213\202\252\214\251\202\302\202\251\202\350\202\334\202\271\202\361[PACK] : %s"  /* ファイルが見つかりません[PACK] : %s */
#define ERR_DATA    "\203f\201[\203^\210\331\217\355\202\305\202\267"  /* データ異常です */
#define ERR_MODE "\224\361\221\316\211\236\202\314\203o\201[\203W\203\207\203\223\202\305\202\267"  /* 非対応のバージョンです */

HGLOBAL mem_alloc(DWORD size, char *tag);
int     mem_free(HGLOBAL h);
extern HGLOBAL g_font;
extern int     g_lfg_width, g_lfg_dst_h, g_lfg_left, g_lfg_column, g_lfg_height, g_lfg_ring_pos;
extern BYTE   *g_lfg_dst, *g_lfg_src, g_lfg_trans;
extern BYTE    g_pak_key[], g_lfg_nibbles[], g_lz_ring[RING_SIZE];
extern char    g_pak_name[], g_game_dir[], g_lfg_magic[];
void    str_format(char *out, char *fmt, ...);
extern Pal     g_pal_target[16];
extern int     g_lfg_cols, g_lfg_pitch, g_lfg_rows;
void    rect_set(RECT *r, int x0, int y0, int x1, int y1);
extern WORD    g_pak_count;
int     file_size(HFILE f);
void    game_exit(char *msg);

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8,p_9,p_10,p_11,p_12,p_13;
// FUNCTION 0x40E440
HGLOBAL pak_load(char *name, DWORD *size)
{
    extern int q_2,q_1;
    extern pak_load_pad14;
    extern pak_load_pad19;
    extern pak_load_pad1;
    extern int q_4,q_3;
    extern pak_load_pad18;
    extern int q_5;
    extern int pak_load_pad27;
    extern int q_6;
    extern pak_load_pad3;
    extern int q_8,q_7;
    extern pak_load_pad16;
    extern pak_load_pad20;
    extern int q_10,q_9;
    short found;
    extern int pak_load_pad22;
    extern int q_15,q_14,q_13,q_12,q_11;
    extern pak_load_pad26;
    short j;
    extern int q_17,q_16;
    PakEntry *entry;
    extern pak_load_pad4;
    extern int q_22,q_21,q_20,q_19,q_18;
    extern int pak_load_pad12;
    extern int q_24,q_23;
    HFILE f;
    extern pak_load_pad15;
    extern int q_26,q_25;
    extern pak_load_pad7;
    extern pak_load_pad25;
    OFSTRUCT of;
    extern int pak_load_pad17;
    extern int q_31,q_30,q_29,q_28,q_27;
    extern int pak_load_pad29;
    extern int q_32;
    int k;
    extern pak_load_pad24;
    int n;
    extern int q_33;
    extern pak_load_pad2;
    char buf[80];
    BYTE *p;
    extern pak_load_pad11;
    extern pak_load_pad13;
    short i;
    extern int pak_load_pad10;
    extern int q_35,q_34;
    extern pak_load_pad23;
    extern pak_load_pad9;
    int same;
    extern int q_40,q_39,q_38,q_37,q_36;
    extern pak_load_pad6;
    extern int q_45,q_44,q_43,q_42,q_41;
    char c;
    extern int q_50,q_49,q_48,q_47,q_46;
    short no;
    extern int q_51;
    extern int pak_load_pad28;
    extern int q_53,q_52;
    extern pak_load_pad8;
    extern int q_54;
    extern pak_load_pad21;
    extern int pak_load_pad5;
    extern int q_55;
    char path[256];
    extern int q_56;
    HGLOBAL h;

    str_format(path, "%s\\%s", g_game_dir, name);
    f = OpenFile(path, &of, OF_READ);
    if (f != HFILE_ERROR) {
        n = file_size(f);
        h = mem_alloc(n, name);
        if (!h) {
            _lclose(f);
            str_format(buf, ERR_ALLOC, name);
            game_exit(buf);
            return 0;
        }
        p = mem_lock(h);
        _lread(f, p, n);
        _lclose(f);
        mem_unlock(h);
    } else {
        entry = mem_lock(g_font);
        {
        char      key[11];
        for (i = 0; i < 11; i++)
            key[i] = ' ';
        i = 0;
        for (j = 0; j < 11; j++) {
            c = name[i++];
            if (c != '.') {
                if (c >= 'a' && c <= 'z')
                    c -= 'a' - 'A';
                key[j] = c;
            } else {
                j = 7;
            }
        }
        found = -1;
        for (no = 0; no < g_pak_count; no++) {
            same = 1;
            for (i = 0; i < 11; i++) {
                if (entry[no].name[i] != key[i]) {
                    same = 0;
                    break;
                }
            }
            if (same == 1) {
                found = no;
                break;
            }
        }
        }
        if (found == -1) {
            mem_unlock(g_font);
            str_format(buf, ERR_MISSING, name);
            game_exit(buf);
            return 0;
        }
        {
        int offset;

        entry += found;
        offset = entry->offset;
        n = entry->size;
        str_format(buf, "pk:%s", name);
        h = mem_alloc(n, buf);
        if (!h) {
            mem_unlock(g_font);
            str_format(buf, ERR_ALLOC, name);
            game_exit(buf);
            return 0;
        }
        p = mem_lock(h);
        str_format(path, "%s\\%s", g_game_dir, g_pak_name);
        f = OpenFile(path, &of, OF_READ);
        if (f == HFILE_ERROR) {
            mem_unlock(h);
            mem_free(h);
            mem_unlock(g_font);
            str_format(buf, ERR_OPEN, g_pak_name);
            game_exit(buf);
            return 0;
        }
        _llseek(f, offset, 0);
        _lread(f, p, n);
        _lclose(f);
        }
        for (k = 0; k < n; k++)
            p[k] -= g_pak_key[k % 11];
        mem_unlock(h);
        mem_unlock(g_font);
    }
    *size = n;
    return h;
}
