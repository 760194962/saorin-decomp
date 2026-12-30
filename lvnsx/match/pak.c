/* PAK archives, LZSS and the LF2 / LFG picture decoders */
#include "match3.h"

// SYMBOL 0x414E70 ??_C@_0BO@ENNJ@?$9D?$9B?$9D?$9C?$9D?$9K?$:Fs?$:B?$;L?$9C?E?$9C?$<H?5?3?5?$:DW?$9KJ?$9Do?$9Db?$9Dt?$9D?$EA?$AA@

HGLOBAL mem_alloc(DWORD size, char *tag);
void    mem_free(HGLOBAL h);
void    str_format(char *out, char *fmt, ...);
void    game_exit(char *msg);
DWORD   file_size(HFILE f);
void    rect_set(RECT *r, int x0, int y0, int x1, int y1);

typedef struct {            /* LEAF256 picture */
    BYTE magic[8];
    WORD x, y, width, height;
    WORD pad;
    WORD trans, base, colours;
} Lf2Header;

typedef struct {            /* LEAFCODE picture */
    char  magic[8];
    BYTE  palette[24];
    short x0, y0, x1, y1;
    char  mode;
    BYTE  trans, pad[2];
    int   size;
} LfgHeader;

typedef struct {
    char  name[12];
    DWORD offset, size, next;
} PakEntry;
extern PALETTEENTRY g_pal_cur[];
extern BYTE *g_lfg_dst;
extern int g_lfg_left;
extern BYTE g_pak_key[11];
extern BYTE *g_lf2_dst;
extern char g_lf2_magic[8];
extern int g_lf2_ring_pos;
extern BYTE g_lf2_ring[];
extern int g_lz_left;
extern DWORD g_lf2_height;
extern int g_lfg_rows;
extern char g_lfg_magic[8];
extern WORD g_scn_pak_count;
extern BYTE g_lz_ring[];
extern HGLOBAL g_dat_pak_index;
extern BYTE *g_lz_src;
extern BYTE *g_lfg_src;
extern int g_lf2_width;
extern int g_lf2_cols;
extern int g_lfg_dst_h;
extern int g_lf2_base;
extern HWND g_hwnd;
extern BYTE *g_lf2_src;
extern BYTE g_lfg_nibbles[];
extern int g_lz_ring_pos;
extern HGLOBAL g_scn_pak_index;
extern char g_pak_magic[8];
extern int g_lf2_rows;
extern int g_lfg_width;
extern int g_lf2_trans;
extern WORD g_dat_pak_count;
extern int g_lf2_pitch;
extern int g_lfg_ring_pos;
extern char g_game_dir[];
extern int g_lf2_left;
extern BYTE g_lfg_trans;
extern int g_lfg_pitch;
extern int g_lfg_column;
extern int g_lf2_dst_h;
extern int g_lfg_cols;
extern int g_lfg_height;
extern BYTE *g_lz_dst;

#define DIB_PIXELS 0x428
#define RING_SIZE  (4096 + 17)
#define ERR_OPEN    "\203t\203@\203C\203\213\202\252\212J\202\257\202\334\202\271\202\361 : %s"  /* ファイルが開けません : %s */
#define ERR_ALLOC   "\203\201\203\202\203\212\225s\221\253\202\305\202\267 : %s"  /* メモリ不足です : %s */
#define ERR_WRONG   "\203t\203@\203C\203\213\202\252\210\341\202\242\202\334\202\267 : %s"  /* ファイルが違います : %s */
#define ERR_MISSING "\203t\203@\203C\203\213\202\252\214\251\202\302\202\251\202\350\202\334\202\271\202\361[PACK] : %s"  /* ファイルが見つかりません[PACK] : %s */
#define ERR_DATA    "\203f\201[\203^\210\331\217\355\202\305\202\267"  /* データ異常です */
#define ERR_SIZE "\203T\203C\203Y\203I\201[\203o\201[\202\305\202\267"  /* サイズオーバーです */
#define ERR_COLOURS "\203p\203\214\203b\203g\203I\201[\203o\201[\202\305\202\267"  /* パレットオーバーです */
#define ERR_MODE "\224\361\221\316\211\236\202\314\203o\201[\203W\203\207\203\223\202\305\202\267"  /* 非対応のバージョンです */
#define ERR_UNPACK "\203\201\203\202\203\212\225s\221\253\202\305\202\267 : \223W\212J\203o\203b\203t\203@"  /* メモリ不足です : 展開バッファ */

int  lf2_decode(BYTE *dst, PALETTEENTRY *pal, BYTE *img, short dst_w, short dst_h,
                short x, short y, int trans, int base, int use_offset);
int  lfg_decode(BYTE *dst, WORD *index, BYTE *img, short dst_w, short dst_h,
                short x, short y, int use_offset);
void image_shrink(BYTE *dst, BYTE *src, DWORD width, DWORD height);

// FUNCTION 0x409E20
int lzss_decode(BYTE *dst, BYTE *src)
{
    g_lz_dst = dst;
    g_lz_src = src;
    g_lz_left = *(int *)g_lz_src;
    g_lz_src += 4;
    if (g_lz_left <= 0)
        return 0;
    g_lz_ring_pos = 4096 - 18;
    memset(g_lz_ring, 0, RING_SIZE);
    __asm {
        pushfd
        pushad
        push ebp
        cld
        mov edi, g_lz_dst
        mov esi, g_lz_src
        mov edx, g_lz_left
        mov ebp, g_lz_ring_pos
    group:
        lodsb
        mov ah, 0FFh
        xchg al, ah
        mov cx, ax
    bit:
        shl cx, 1
        jc copy
        lodsb
        not al
        mov g_lz_ring[ebp], al
        inc ebp
        and ebp, 0FFFh
        stosb
        dec edx
        jz done
        jmp next
    copy:
        lodsw
        not ax
        movzx ebx, ax
        shr ebx, 4
        and al, 0Fh
        add al, 3
    again:
        push eax
        mov al, g_lz_ring[ebx]
        mov g_lz_ring[ebp], al
        inc ebx
        inc ebp
        and ebx, 0FFFh
        and ebp, 0FFFh
        stosb
        dec edx
        jz donea
        pop eax
        dec al
        jnz again
    next:
        or cl, cl
        jnz bit
        cmp edx, 0
        jg group
        jmp done
    donea:
        pop eax
    done:
        pop ebp
        popad
        popfd
    }
    return 1;
}

// FUNCTION 0x409F00
HGLOBAL lzss_decode_alloc(BYTE *src, char *tag)
{
    char    buf[80];
    HGLOBAL h;
    BYTE   *p;

    h = mem_alloc(*(DWORD *)src, tag);
    if (!h) {
        str_format(buf, ERR_UNPACK);
        game_exit(buf);
        return 0;
    }
    p = (BYTE *)mem_lock(h);
    lzss_decode(p, src);
    mem_unlock(h);
    return h;
}

