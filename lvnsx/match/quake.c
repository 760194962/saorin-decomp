#include "match.h"
#include "state.h"

typedef struct { short x, y; } Shift;

extern Shift g_quake[7];
extern BYTE *g_lock, *g_lock_bits;

HGLOBAL mem_alloc(DWORD size, char *name);
void    mem_free(HGLOBAL h);
DWORD   tick_now(void);
void    present_all(RECT *r);
void    wait_since(DWORD t, short n);
void    se_load(BYTE n);
void    se_play(WORD loops, WORD param);
void    se_fade_out(void), se_free(void);

/* Shakes the picture seven times, with sound 3 unless one is already playing */
// FUNCTION 0x40C580
void quake(void)
{
    HGLOBAL h;
    BYTE *save;
    DWORD t;
    int x;
    int y;
    int off;
    int i;
    BYTE old;

    g_lock = mem_lock(g_front_buffer);
    g_lock_bits = g_lock + 0x428;
    h = mem_alloc(0x3E800, "quake buf");
    save = mem_lock(h);
    old = 0xFF;
    if (g_state.se_playing == 0) {
        old = g_state.se_no;
        se_load(3);
        se_play(1, 0);
    }
    __asm {
        pushfd
        pushad
        cld
        mov ecx, 64000
        mov edi, save
        mov esi, g_lock_bits
        rep movsd
        popad
        popfd
    }
    for (i = 0; i < 7; i++) {
        t = tick_now();
        x = g_quake[i].x;
        y = g_quake[i].y;
        off = y * 640 + x;
    __asm {
        pushfd
        pushad
        cld
        mov ecx, 64000
        mov edi, g_lock_bits
        mov esi, save
        mov eax, off
        cmp eax, 0
        jl L1
        add esi, eax
        shr eax, 2
        sub ecx, eax
        jmp L2
    L1:
        neg eax
        add edi, eax
        shr eax, 2
        sub ecx, eax
    L2:
        rep movsd
        xor eax, eax
        mov edi, g_lock_bits
        mov ecx, 400
        mov edx, x
        cmp edx, 0
        je L4
        jl L3
        add edi, 624
    L3:
        stosd
        stosd
        stosd
        stosd
        add edi, 624
        loop L3
    L4:
        xor eax, eax
        mov edi, g_lock_bits
        mov ecx, 2560
        mov edx, y
        cmp edx, 0
        je L6
        jl L5
        add edi, 245760
    L5:
        rep stosd
    L6:
        popad
        popfd
    }
        present_all(0);
        wait_since(t, 4);
    }
    mem_unlock(g_front_buffer);
    mem_unlock(h);
    mem_free(h);
    if (g_state.se_no != 0xFF) {
        se_fade_out();
        se_free();
    }
    if (old != 0xFF)
        se_load(old);
}
