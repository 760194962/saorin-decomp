/* Screen shake, glyphs, the waiting cursor and shifted picture lines */
#include "match.h"

typedef struct { short x, y; } Shift;

extern Shift   g_quake[7];
extern BYTE   *g_lock, *g_lock_bits, *g_lock_pal;
extern HGLOBAL g_knj;
extern WORD    g_view_w, g_view_h;
extern BYTE    g_input_flags;
extern WORD    g_cursor_shown, g_cursor_on, g_cursor_glyph, g_cursor_wait, g_cursor_x, g_cursor_y;

HGLOBAL mem_alloc(DWORD size, char *tag);
int     mem_free(HGLOBAL h);
DWORD   tick_now(void);
void    wait_since(DWORD t, short n);
void    present_all(RECT *r);
void    rect_grow(RECT *r, int x0, int y0, int x1, int y1);
void    input_clear(void);
void    glyph_draw(short x0, short y0, short no, WORD col, WORD shadow);

// FUNCTION 0x408760
void line_shift(BYTE *dst, BYTE *src, int n)
{
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        mov esi, src
        mov ecx, 640
        mov ebx, n
        cmp ebx, 0
        jl L21
        jg L30
        shr ecx, 1
        jae L17
        and byte ptr [edi], 12
        lodsb
        or byte ptr [edi], al
        inc edi
    L17:
        shr ecx, 1
        jae L18
        and word ptr [edi], 3084
        lodsw
        or word ptr [edi], ax
        add edi, 2
    L18:
        or ecx, ecx
        je L20
    L19:
        and dword ptr [edi], 202116108
        lodsd
        or dword ptr [edi], eax
        add edi, 4
        loop L19
    L20:
        popad
        popfd
        jmp L39
    L21:
        neg ebx
        sub ecx, ebx
        xor eax, eax
        xchg ebx, ecx
        shr ecx, 1
        jae L22
        and byte ptr [edi], 12
        inc edi
    L22:
        shr ecx, 1
        jae L23
        and word ptr [edi], 3084
        add edi, 2
    L23:
        or ecx, ecx
        je L25
    L24:
        and dword ptr [edi], 202116108
        add edi, 4
        loop L24
    L25:
        xchg ebx, ecx
        shr ecx, 1
        jae L26
        and byte ptr [edi], 12
        lodsb
        or byte ptr [edi], al
        inc edi
    L26:
        shr ecx, 1
        jae L27
        and word ptr [edi], 3084
        lodsw
        or word ptr [edi], ax
        add edi, 2
    L27:
        or ecx, ecx
        je L29
    L28:
        and dword ptr [edi], 202116108
        lodsd
        or dword ptr [edi], eax
        add edi, 4
        loop L28
    L29:
        popad
        popfd
        jmp L39
    L30:
        sub ecx, ebx
        add esi, ebx
        shr ecx, 1
        jae L31
        and byte ptr [edi], 12
        lodsb
        or byte ptr [edi], al
        inc edi
    L31:
        shr ecx, 1
        jae L32
        and word ptr [edi], 3084
        lodsw
        or word ptr [edi], ax
        add edi, 2
    L32:
        or ecx, ecx
        je L34
    L33:
        and dword ptr [edi], 202116108
        lodsd
        or dword ptr [edi], eax
        add edi, 4
        loop L33
    L34:
        xchg ebx, ecx
        shr ecx, 1
        jae L35
        and byte ptr [edi], 12
        inc edi
    L35:
        shr ecx, 1
        jae L36
        and word ptr [edi], 3084
        add edi, 2
    L36:
        or ecx, ecx
        je L38
    L37:
        and dword ptr [edi], 202116108
        add edi, 4
        loop L37
    L38:
        popad
        popfd
    L39:
    }
}

// FUNCTION 0x409750
void cursor_blink(void)
{
    short i, j;

    if (g_input_flags & 0x30) {
        g_lock = mem_lock(g_front_buffer);
        g_lock_pal = g_lock + 0x28;
        g_lock_bits = g_lock_pal + (g_view_h - g_cursor_y - 1) * g_view_w + g_cursor_x + 0x400;
        for (i = 0; i < 26; i++) {
            for (j = 0; j < 26; j++) {
                *g_lock_bits &= 3;
                g_lock_bits++;
            }
            g_lock_bits -= g_view_w + 26;
        }
        mem_unlock(g_front_buffer);
        g_cursor_shown = g_cursor_on = 0;
        input_clear();
    } else if (g_cursor_wait) {
        g_cursor_wait--;
    } else if (!g_cursor_shown) {
        glyph_draw(g_cursor_x, g_cursor_y, g_cursor_glyph, 8, 4);
        g_cursor_shown = 1;
        g_cursor_wait = 4;
    } else {
        g_lock = mem_lock(g_front_buffer);
        g_lock_pal = g_lock + 0x28;
        g_lock_bits = g_lock_pal + (g_view_h - g_cursor_y - 1) * g_view_w + g_cursor_x + 0x400;
        for (i = 0; i < 26; i++) {
            for (j = 0; j < 26; j++) {
                *g_lock_bits &= 3;
                g_lock_bits++;
            }
            g_lock_bits -= g_view_w + 26;
        }
        mem_unlock(g_front_buffer);
        g_cursor_shown = 0;
        g_cursor_wait = 4;
    }
}
