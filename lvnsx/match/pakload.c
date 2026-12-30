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

int     file_size(HFILE f);
void    game_exit(char *msg);
void    rect_set(RECT *r, int x0, int y0, int x1, int y1);
extern HGLOBAL g_font;
extern WORD    g_pak_count;
int     mem_free(HGLOBAL h);
HGLOBAL mem_alloc(DWORD size, char *tag);
extern Pal     g_pal_target[16];
extern int     g_lfg_cols, g_lfg_pitch, g_lfg_rows;
extern BYTE    g_pak_key[], g_lfg_nibbles[], g_lz_ring[RING_SIZE];
extern char    g_pak_name[], g_ini_value[], g_lfg_magic[];
void    str_format(char *out, char *fmt, ...);
extern BYTE   *g_lfg_dst, *g_lfg_src, g_lfg_trans;
extern int     g_lfg_width, g_lfg_dst_h, g_lfg_left, g_lfg_column, g_lfg_height, g_lfg_ring_pos;

extern int ctx_pak_load_0,ctx_pak_load_1,ctx_pak_load_2,ctx_pak_load_3,ctx_pak_load_4,ctx_pak_load_5,ctx_pak_load_6,ctx_pak_load_7,ctx_pak_load_8,ctx_pak_load_9,ctx_pak_load_10,ctx_pak_load_11,ctx_pak_load_12,ctx_pak_load_13,ctx_pak_load_14,ctx_pak_load_15,ctx_pak_load_16,ctx_pak_load_17,ctx_pak_load_18,ctx_pak_load_19,ctx_pak_load_20,ctx_pak_load_21,ctx_pak_load_22,ctx_pak_load_23,ctx_pak_load_24,ctx_pak_load_25,ctx_pak_load_26,ctx_pak_load_27,ctx_pak_load_28,ctx_pak_load_29,ctx_pak_load_30,ctx_pak_load_31,ctx_pak_load_32,ctx_pak_load_33,ctx_pak_load_34,ctx_pak_load_35,ctx_pak_load_36,ctx_pak_load_37,ctx_pak_load_38,ctx_pak_load_39,ctx_pak_load_40,ctx_pak_load_41,ctx_pak_load_42,ctx_pak_load_43,ctx_pak_load_44,ctx_pak_load_45,ctx_pak_load_46,ctx_pak_load_47,ctx_pak_load_48,ctx_pak_load_49,ctx_pak_load_50,ctx_pak_load_51,ctx_pak_load_52,ctx_pak_load_53,ctx_pak_load_54,ctx_pak_load_55,ctx_pak_load_56,ctx_pak_load_57,ctx_pak_load_58,ctx_pak_load_59,ctx_pak_load_60,ctx_pak_load_61,ctx_pak_load_62,ctx_pak_load_63,ctx_pak_load_64,ctx_pak_load_65,ctx_pak_load_66,ctx_pak_load_67,ctx_pak_load_68,ctx_pak_load_69,ctx_pak_load_70,ctx_pak_load_71,ctx_pak_load_72,ctx_pak_load_73,ctx_pak_load_74,ctx_pak_load_75,ctx_pak_load_76,ctx_pak_load_77,ctx_pak_load_78,ctx_pak_load_79,ctx_pak_load_80,ctx_pak_load_81,ctx_pak_load_82,ctx_pak_load_83,ctx_pak_load_84,ctx_pak_load_85,ctx_pak_load_86,ctx_pak_load_87,ctx_pak_load_88,ctx_pak_load_89,ctx_pak_load_90,ctx_pak_load_91,ctx_pak_load_92,ctx_pak_load_93,ctx_pak_load_94,ctx_pak_load_95,ctx_pak_load_96,ctx_pak_load_97,ctx_pak_load_98,ctx_pak_load_99,ctx_pak_load_100,ctx_pak_load_101,ctx_pak_load_102,ctx_pak_load_103,ctx_pak_load_104,ctx_pak_load_105,ctx_pak_load_106,ctx_pak_load_107,ctx_pak_load_108,ctx_pak_load_109,ctx_pak_load_110,ctx_pak_load_111,ctx_pak_load_112,ctx_pak_load_113,ctx_pak_load_114,ctx_pak_load_115,ctx_pak_load_116,ctx_pak_load_117,ctx_pak_load_118,ctx_pak_load_119,ctx_pak_load_120,ctx_pak_load_121,ctx_pak_load_122,ctx_pak_load_123,ctx_pak_load_124,ctx_pak_load_125,ctx_pak_load_126,ctx_pak_load_127,ctx_pak_load_128,ctx_pak_load_129,ctx_pak_load_130,ctx_pak_load_131,ctx_pak_load_132,ctx_pak_load_133,ctx_pak_load_134,ctx_pak_load_135,ctx_pak_load_136,ctx_pak_load_137,ctx_pak_load_138,ctx_pak_load_139,ctx_pak_load_140,ctx_pak_load_141,ctx_pak_load_142,ctx_pak_load_143,ctx_pak_load_144,ctx_pak_load_145,ctx_pak_load_146,ctx_pak_load_147,ctx_pak_load_148,ctx_pak_load_149,ctx_pak_load_150;
// FUNCTION 0x40E440
HGLOBAL pak_load(char *name, DWORD *size)
{
    short i;
    extern int pak_load_pad5,pak_load_pad4,pak_load_pad3,pak_load_pad2,pak_load_pad1;
    int n;
    int k;
    int same;
    extern int pak_load_pad10,pak_load_pad9,pak_load_pad8,pak_load_pad7,pak_load_pad6;
    char path[256];
    short no;
    short j;
    extern int pak_load_pad12,pak_load_pad11;
    HFILE f;
    extern int pak_load_pad17,pak_load_pad16,pak_load_pad15,pak_load_pad14,pak_load_pad13;
    OFSTRUCT of;
    extern int pak_load_pad22,pak_load_pad21,pak_load_pad20,pak_load_pad19,pak_load_pad18;
    char c;
    extern int pak_load_pad27,pak_load_pad26,pak_load_pad25,pak_load_pad24,pak_load_pad23;
    char buf[80];
    short found;
    extern int pak_load_pad28;
    PakEntry *entry;
    BYTE *p;
    extern int pak_load_pad29;
    HGLOBAL h;

    str_format(path, "%s\\%s", g_ini_value, name);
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
        str_format(path, "%s\\%s", g_ini_value, g_pak_name);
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
