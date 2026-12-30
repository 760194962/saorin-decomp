#include "match.h"
#include "state.h"

typedef struct { BYTE r, g, b, f; } Pal;

extern HGLOBAL g_scn_text;
extern short   g_wave_v_phase, g_wave_v_amp;
extern WORD    g_low, g_bpp, g_fade_steps, g_skip;
extern BYTE    g_msg_overlay_active, g_pal_shown;
extern Pal     g_pal_target[];

void  pal_copy(Pal *d, Pal *s);
void  pal_apply(void), pal_black(void);
void *mem_wire(HGLOBAL h);
void  mem_unwire(HGLOBAL h);
void  msg_overlay_init(WORD x, WORD y, BYTE *src, WORD col, WORD shadow);
void  msg_overlay_step(void);
DWORD tick_now(void);
short sin_deg(short a);
void  pal_mix_text(short a, short b);
void  pal_mix(short a, short b);
void  present_all(RECT *r);
void  wait_since(DWORD t0, short n);
void  buffer_mask(HGLOBAL h);
void  buffer_copy(HGLOBAL d, HGLOBAL s);
void  bg_load(BYTE no);
void  screen_clear_front(HGLOBAL h);
void  pal_dim_in(int speed);

/* Like text_show, but the picture sways up and down: each line is taken from a line a little above or below it.
 * Lines from outside the picture come out black. */
// FUNCTION 0x408880
void text_show_wave(short id, short in, short out)
{
    Pal pal[16];
    BYTE *src, *dst, *mes;
    DWORD t0;
    int   off, from;
    short level, i, y;
    WORD  state, quiet, slow;

    pal_copy(pal, g_pal_target);
    for (i = 0; i < 4; i++) {
        g_pal_target[i].r = g_pal_target[i].r * 10 / 15;
        g_pal_target[i].g = g_pal_target[i].g * 10 / 15;
        g_pal_target[i].b = g_pal_target[i].b * 10 / 15;
    }
    for (i = 4; i < 8; i++) {
        g_pal_target[i].r = 0;
        g_pal_target[i].g = 0;
        g_pal_target[i].b = 0;
    }
    for (i = 8; i < 16; i++) {
        g_pal_target[i].r = 0xFF;
        g_pal_target[i].g = 0xFF;
        g_pal_target[i].b = 0xFF;
    }
    if (in != 1)
        pal_apply();
    else
        pal_black();
    slow = g_low == 0;
    if (g_bpp > 8)
        slow = 0;
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    mes = (BYTE *)mem_wire(g_scn_text);
    mes += ((WORD *)mes)[id + 1];
    msg_overlay_init(16, 10, mes, 15, 0);
    state = (WORD)in == 0;
    if (in == 1)
        level = 0;
    else
        level = g_fade_steps;
    if (in == 2)
        g_wave_v_phase = g_wave_v_amp = 0;
    else
        g_wave_v_amp = 128;
    while (1) {
        t0 = tick_now();
        quiet = 0;
        off = 0;
        for (y = 0; y < 400; y++) {
            from = (short)(sin_deg(g_wave_v_phase + y * 2) * g_wave_v_amp / 0x40000) + y;
            if (from >= 0 && from < 400) {
                from *= 640;
                __asm {
                    pushfd
                    pushad
                    cld
                    mov     ecx, 160
                    mov     edi, dst
                    add     edi, off
                    mov     esi, src
                    add     esi, from
                copy:
                    mov     eax, [edi]
                    and     eax, 0C0C0C0Ch
                    or      eax, [esi]
                    stosd
                    add     esi, 4
                    loop    copy
                    popad
                    popfd
                }
            } else {
                __asm {
                    pushfd
                    pushad
                    cld
                    mov     ecx, 160
                    mov     edi, dst
                    add     edi, off
                    mov     eax, 0C0C0C0Ch
                blank:
                    and     [edi], eax
                    add     edi, 4
                    loop    blank
                    popad
                    popfd
                }
            }
            off += 640;
        }
        g_wave_v_phase += 3;
        if (g_wave_v_phase >= 360)
            g_wave_v_phase -= 360;
        if (state == 0) {
            if (in == 1) {
                if (level < g_fade_steps) {
                    if (g_bpp <= 8) {
                        level += 3;
                        if (level >= g_fade_steps)
                            level = g_fade_steps;
                    } else
                        level++;
                    pal_mix_text(level, 0);
                    if (g_bpp > 8)
                        quiet = 1;
                } else {
                    state = 1;
                }
            } else if (in == 2) {
                if (g_wave_v_amp < 128) {
                    if (slow)
                        g_wave_v_amp++;
                    else
                        g_wave_v_amp += 8;
                } else {
                    g_wave_v_amp = 128;
                    state = 1;
                }
            } else {
                state = 1;
            }
        } else if (!g_msg_overlay_active && state == 1) {
            state = 2;
        } else if (state == 2) {
            if (out == 1) {
                if (level == 0)
                    break;
                if (g_bpp <= 8) {
                    level -= 3;
                    if (level < 0)
                        level = 0;
                    pal_mix(level, 0);
                    if (g_bpp > 8)
                        quiet = 1;
                } else {
                    level--;
                    pal_mix(level, 0);
                    if (g_bpp > 8)
                        quiet = 1;
                }
            } else if (out == 2) {
                if (g_wave_v_amp > 0) {
                    if (slow)
                        g_wave_v_amp -= 2;
                    else
                        g_wave_v_amp -= 16;
                } else {
                    g_wave_v_amp = 0;
                    break;
                }
            } else {
                break;
            }
        }
        if (!g_msg_overlay_active) {
            if (g_skip == 1)
                break;
        } else {
            msg_overlay_step();
        }
        if (!quiet)
            present_all(NULL);
        wait_since(t0, 1);
    }
    mem_unwire(g_scn_text);
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    if (out == 0) {
        pal_copy(g_pal_target, pal);
        buffer_mask(g_front_buffer);
        g_pal_shown = 3;
        present_all(NULL);
    } else if (out == 1) {
        pal_copy(g_pal_target, pal);
        pal_black();
        bg_load(0);
        screen_clear_front(g_front_buffer);
        pal_dim_in(1);
    } else if (out == 2) {
        buffer_copy(g_front_buffer, g_back_buffer);
        pal_copy(g_pal_target, pal);
        pal_mix_text(g_fade_steps * 10 / 15, 0);
        g_pal_shown = 3;
        present_all(NULL);
    }
}
