/* The LEAFCODE picture decoder */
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

extern int     g_lfg_width, g_lfg_dst_h, g_lfg_left, g_lfg_column, g_lfg_height, g_lfg_ring_pos;
HGLOBAL mem_alloc(DWORD size, char *tag);
void    str_format(char *out, char *fmt, ...);
extern WORD    g_pak_count;
int     file_size(HFILE f);
void    rect_set(RECT *r, int x0, int y0, int x1, int y1);
extern int     g_lfg_cols, g_lfg_pitch, g_lfg_rows;
extern HGLOBAL g_font;
void    game_exit(char *msg);
int     mem_free(HGLOBAL h);
extern Pal     g_pal_target[16];
extern BYTE   *g_lfg_dst, *g_lfg_src, g_lfg_trans;
extern char    g_pak_name[], g_ini_value[], g_lfg_magic[];
extern BYTE    g_pak_key[], g_lfg_nibbles[], g_lz_ring[RING_SIZE];

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8;
// FUNCTION 0x409970
int lfg_decode(BYTE *dst, WORD *index, BYTE *img, short dst_w, short dst_h, short x, short y, int use_offset)
{
    LfgHeader *head = (LfgHeader *)img;
    BYTE rgb[48];
    int  i, j;

    g_lfg_dst = dst;
    g_lfg_pitch = dst_w;
    g_lfg_dst_h = dst_h;
    g_lfg_src = img + sizeof(LfgHeader);
    for (i = 0; i < 8; i++) {
        if (head->magic[i] != g_lfg_magic[i]) {
            MessageBox(g_hwnd, ERR_DATA, "\202f\202q\202o\223W\212J\203G\203\211\201[", MB_ICONSTOP);
            return 0;
        }
    }
    for (i = 0; i < 24; i++) {
        rgb[i * 2] = img[i + 8] >> 4;
        rgb[i * 2 + 1] = img[i + 8] & 0x0F;
    }
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 3; j++)
            rgb[i * 3 + j] = rgb[i * 3 + j] * 255u / 15;
        g_pal_target[i].r = rgb[i * 3];
        g_pal_target[i].g = rgb[i * 3 + 1];
        g_pal_target[i].b = rgb[i * 3 + 2];
        g_pal_target[i].f = PC_RESERVED;
    }
    g_pal_target[15].r = g_pal_target[15].g = g_pal_target[15].b = 0xFF;
    for (j = 0; j < 16; j++)
        index[j] = j;
    if (head->mode >= 2) {
        MessageBox(g_hwnd, ERR_MODE, "\202f\202q\202o\223W\212J\203G\203\211\201[", MB_ICONSTOP);
        return 0;
    }
    g_lfg_width = g_lfg_cols = (head->x1 - head->x0) * 8 + 8;
    g_lfg_height = g_lfg_rows = head->y1 - head->y0 + 1;
    g_lfg_trans = head->trans;
    g_lfg_left = head->size;
    if (g_lfg_left <= 0)
        return 0;
    g_lfg_column = g_lfg_rows * g_lfg_pitch;
    g_lfg_dst += (g_lfg_dst_h - 1) * g_lfg_pitch;
    if (use_offset == 1) {
        x += head->x0 * 8;
        y += head->y0;
    }
    g_lfg_dst += x - y * g_lfg_pitch;
    rect_set(&g_dirty_rect, x, y, x + g_lfg_width, y + g_lfg_height);
    g_lfg_ring_pos = 4096 - 18;
    memset(g_lz_ring, 0, RING_SIZE);
    if (head->mode == 0) {
        __asm {
            pushfd
            pushad
            push ebp
            cld
            mov edi, g_lfg_dst
            mov esi, g_lfg_src
            mov edx, g_lfg_left
            mov ebp, g_lfg_ring_pos
            mov ecx, g_lfg_rows
        c_group:
            lodsb
            mov ah, 0FFh
            xchg al, ah
        c_bit:
            shl ax, 1
            push eax
            jnc c_copy
            movzx eax, byte ptr [esi]
            inc esi
            lea ebx, g_lfg_nibbles
            add ebx, eax
            mov al, [ebx]
            mov g_lz_ring[ebp], al
            inc ebp
            and ebp, 0FFFh
            mov ah, al
            shr al, 4
            cmp al, g_lfg_trans
            je c_left1
            mov [edi], al
        c_left1:
            inc edi
            and ah, 0Fh
            cmp ah, g_lfg_trans
            je c_right1
            mov [edi], ah
        c_right1:
            dec edx
            je c_donea
            dec edi
            sub edi, g_lfg_pitch
            dec ecx
            jne c_next
            add edi, g_lfg_column
            add edi, 2
            mov ecx, g_lfg_cols
            sub ecx, 2
            je c_donea
            mov g_lfg_cols, ecx
            mov ecx, g_lfg_height
            jmp c_next
        c_copy:
            lodsw
            movzx ebx, ax
            shr ebx, 4
            and al, 0Fh
            add al, 3
        c_again:
            push eax
            mov al, g_lz_ring[ebx]
            mov g_lz_ring[ebp], al
            inc ebx
            inc ebp
            and ebx, 0FFFh
            and ebp, 0FFFh
            mov ah, al
            shr al, 4
            cmp al, g_lfg_trans
            je c_left2
            mov [edi], al
        c_left2:
            inc edi
            and ah, 0Fh
            cmp ah, g_lfg_trans
            je c_right2
            mov [edi], ah
        c_right2:
            dec edx
            je c_doneb
            dec edi
            sub edi, g_lfg_pitch
            dec ecx
            jne c_more
            add edi, g_lfg_column
            add edi, 2
            mov ecx, g_lfg_cols
            sub ecx, 2
            je c_doneb
            mov g_lfg_cols, ecx
            mov ecx, g_lfg_height
        c_more:
            pop eax
            dec al
            jnz c_again
        c_next:
            pop eax
            or al, al
            jnz c_bit
            cmp edx, 0
            jg c_group
            jmp c_done
        c_doneb:
            pop eax
        c_donea:
            pop eax
        c_done:
            pop ebp
            popad
            popfd
        }
    } else if (head->mode == 1) {
        __asm {
            pushfd
            pushad
            push ebp
            cld
            mov edi, g_lfg_dst
            mov esi, g_lfg_src
            mov edx, g_lfg_left
            mov ebp, g_lfg_ring_pos
            mov ecx, g_lfg_cols
        r_group:
            lodsb
            mov ah, 0FFh
            xchg al, ah
        r_bit:
            shl ax, 1
            push eax
            jnc r_copy
            movzx eax, byte ptr [esi]
            inc esi
            lea ebx, g_lfg_nibbles
            add ebx, eax
            mov al, [ebx]
            mov g_lz_ring[ebp], al
            inc ebp
            and ebp, 0FFFh
            mov ah, al
            shr al, 4
            cmp al, g_lfg_trans
            je r_left1
            mov [edi], al
        r_left1:
            inc edi
            and ah, 0Fh
            cmp ah, g_lfg_trans
            je r_right1
            mov [edi], ah
        r_right1:
            dec edx
            je r_donea
            inc edi
            sub ecx, 2
            jne r_next
            sub edi, g_lfg_pitch
            sub edi, g_lfg_width
            mov ecx, g_lfg_rows
            dec ecx
            je r_donea
            mov g_lfg_rows, ecx
            mov ecx, g_lfg_width
            jmp r_next
        r_copy:
            lodsw
            movzx ebx, ax
            shr ebx, 4
            and al, 0Fh
            add al, 3
        r_again:
            push eax
            mov al, g_lz_ring[ebx]
            mov g_lz_ring[ebp], al
            inc ebx
            inc ebp
            and ebx, 0FFFh
            and ebp, 0FFFh
            mov ah, al
            shr al, 4
            cmp al, g_lfg_trans
            je r_left2
            mov [edi], al
        r_left2:
            inc edi
            and ah, 0Fh
            cmp ah, g_lfg_trans
            je r_right2
            mov [edi], ah
        r_right2:
            dec edx
            je r_doneb
            inc edi
            sub ecx, 2
            jne r_more
            sub edi, g_lfg_pitch
            sub edi, g_lfg_width
            mov ecx, g_lfg_rows
            dec ecx
            je r_doneb
            mov g_lfg_rows, ecx
            mov ecx, g_lfg_width
        r_more:
            pop eax
            dec al
            jnz r_again
        r_next:
            pop eax
            or al, al
            jnz r_bit
            cmp edx, 0
            jg r_group
            jmp r_done
        r_doneb:
            pop eax
        r_donea:
            pop eax
        r_done:
            pop ebp
            popad
            popfd
        }
    }
    return 1;
}
