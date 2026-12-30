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
            mov eax, 10101010h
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
    g_state.chr2_r = g_state.chr2_c = g_state.chr2_l = 0xFF;
}

extern int ctx_trans_in_0;

void trans_cut_fade(void), in_2(void), in_3(void), in_4(void), in_5(void), trans_in_a(void), trans_in_b(void);
void in_8(void), in_9(void), in_10(void), in_11(void), trans_in_11(void), trans_in_a2(void), in_13(void);
void in_wipe(int dir), in_18(void), in_19(void), trans_in_31(void);

/* Shows the back buffer with effect n */
extern int ctx_trans_in_0,ctx_trans_in_1;
// FUNCTION 0x406080
void trans_in(short n)
{
    if (g_skip == 1)
        n = 11;
    if (g_low == 1)
        n = 0;
    switch (n) {
    default:
        trans_cut_fade();
        break;
    case 0:
        trans_cut_fade();
        break;
    case 1:
        in_2();
        break;
    case 2:
        in_3();
        break;
    case 3:
        in_4();
        break;
    case 4:
        in_5();
        break;
    case 5:
        trans_in_a();
        break;
    case 6:
        trans_in_b();
        break;
    case 7:
        in_8();
        break;
    case 8:
        in_9();
        break;
    case 9:
        in_10();
        break;
    case 10:
        in_11();
        break;
    case 11:
        trans_in_11();
        break;
    case 12:
        trans_in_a2();
        break;
    case 13:
        in_13();
        break;
    case 14:
        in_wipe(0);
        break;
    case 15:
        in_wipe(1);
        break;
    case 16:
        in_wipe(2);
        break;
    case 17:
        in_wipe(3);
        break;
    case 18:
        in_18();
        break;
    case 19:
        in_19();
        break;
    case 20:
        trans_in_31();
        break;
    }
}

void scene_clear(void), out_2(void), out_3(void), out_4(void), out_5(void), scene_clear_a(void), scene_clear_b(void);
void out_8(void), out_9(void), out_10(void), out_11(void), scene_clear_now(void), out_13(void), out_wipe(int dir);
void out_19(void), scene_clear2(void);

/* Takes the picture off the screen with effect n */
// FUNCTION 0x40EE70
void trans_out(short n)
{
    if (g_skip == 1)
        n = 11;
    if (g_low == 1)
        n = 0;
    switch (n) {
    default:
        scene_clear();
        break;
    case 0:
        scene_clear();
        break;
    case 1:
        out_2();
        break;
    case 2:
        out_3();
        break;
    case 3:
        out_4();
        break;
    case 4:
        out_5();
        break;
    case 5:
        scene_clear_a();
        break;
    case 6:
        scene_clear_b();
        break;
    case 7:
        out_8();
        break;
    case 8:
        out_9();
        break;
    case 9:
        out_10();
        break;
    case 10:
        out_11();
        break;
    case 11:
        scene_clear_now();
        break;
    case 12:
        scene_clear();
        break;
    case 13:
        out_13();
        break;
    case 14:
        out_wipe(0);
        break;
    case 15:
        out_wipe(1);
        break;
    case 16:
        out_wipe(2);
        break;
    case 17:
        out_wipe(3);
        break;
    case 18:
        scene_clear();
        break;
    case 19:
        out_19();
        break;
    case 20:
        scene_clear2();
        break;
    }
    g_state.cg_no = g_state.a56 = g_state.a54 = 0xFF;
}
