/* Scene transitions: 402A90 clears the picture, 408980 brings the new one in */
#include "match.h"
#include "state.h"

extern WORD g_low;

void scene_clear(void), scene_clear_a(void), scene_clear_b(void), scene_clear_now(void), scene_clear2(void);
void out_2(void), out_3(void), out_4(void), out_5(void), out_8(void), out_9(void), out_10(void), out_11(void);
void in_2(void), in_3(void), in_4(void), in_5(void), in_8(void), in_9(void), in_10(void), in_11(void);
void trans_cut_fade(void), trans_in_a(void), trans_in_b(void), trans_in_11(void), trans_in_a2(void);
void  pal_apply(void);
DWORD tick_now(void);
void  wait_since(DWORD t, short n);
void  buffer_clear(HGLOBAL h);
void  present_all(RECT *r);

extern int ctx_trans_out_0,ctx_trans_out_1,ctx_trans_out_2,ctx_trans_out_3,ctx_trans_out_4,ctx_trans_out_5,ctx_trans_out_6,ctx_trans_out_7,ctx_trans_out_8,ctx_trans_out_9,ctx_trans_out_10,ctx_trans_out_11,ctx_trans_out_12,ctx_trans_out_13;
// FUNCTION 0x407060
void in_11(void)
{
    BYTE *dst, *src;
    DWORD t;
    int   i;

    pal_apply();
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    for (i = 0; i < 16; i++) {
        t = tick_now();
        __asm {
            pushfd
            pushad
            cld
            mov edi, dst
            mov esi, src
            add edi, i
            add esi, i
            mov ecx, 16000
        dot:
            movsb
            add edi, 15
            add esi, 15
            loop dot
            popad
            popfd
        }
        present_all(0);
        wait_since(t, 1);
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
}

// FUNCTION 0x40FE50
void out_11(void)
{
    BYTE *dst;
    DWORD t;
    int   i;

    pal_apply();
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    for (i = 0; i < 16; i++) {
        t = tick_now();
        __asm {
            pushfd
            pushad
            cld
            mov edi, dst
            add edi, i
            xor eax, eax
            mov ecx, 16000
        dot:
            stosb
            add edi, 15
            loop dot
            popad
            popfd
        }
        present_all(0);
        wait_since(t, 1);
    }
    mem_unlock(g_front_buffer);
    buffer_clear(g_back_buffer);
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
}

extern int ctx_trans_in_0;
