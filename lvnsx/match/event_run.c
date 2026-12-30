/* Runs a scenario's event part: the commands that load pictures, start music and show the text */
#include "match.h"
#include "state.h"

typedef struct { BYTE r, g, b, f; } Pal;

void *mem_wire(HGLOBAL h);
void  mem_unwire(HGLOBAL h);
void *mem_lock(HGLOBAL h);
HGLOBAL mem_alloc(DWORD size, char *tag);
int   handle_free(HGLOBAL *h);
BYTE *text_cmd(BYTE *p);
BYTE *choice(BYTE *p);
void  wait_ticks(short n);
void  wait_confirm(void);
void  scn_load(BYTE no, BYTE start);
void  state_keep_a(void);
void  state_return(short fade);
void  present_all(RECT *r);
void  bg_load(BYTE no), bg_restore(BYTE pos), bg_free(void), bg_fill(WORD col);
void  buffer_copy(HGLOBAL d, HGLOBAL s);
void  trans_out(short n), trans_in(short n);
void  cg_load(WORD no), vis_load(WORD no);
void  chr_load(BYTE pos, BYTE no);
void  trans_cut(void), trans_half(BYTE n), trans_lines(void), trans_lines_half(BYTE n);
void  trans_a(void), trans_a_half(BYTE n), trans_b(void), trans_b_half(BYTE n);
void  effect_start(BYTE no, BYTE fade);
BYTE  ask_yesno(BYTE *text);
void  log_add(BYTE msg);
void  text_show(WORD no, WORD a, WORD b);
void  text_show_wave(WORD no, WORD a, WORD b);
BYTE *script_run(WORD left, WORD top, BYTE *p, WORD col, WORD shadow, int type, int scenario);
void  pal_apply(void), pal_black(void), pal_save(void), pal_restore(void), pal_undim(void), pal_dim(void);
void  pal_fade_out(short n), pal_fade_in(short n), pal_white_out(short n), pal_white_in(short n);
void  pal_dim_in(short n), fade_out(short n);
void  cd_play(BYTE n), cd_pause_mark(void), cd_stop(void), cd_fade_out(void), cd_wait_end(void);
void  nop_40C570(void);
void  quake(void), effect_claw(void), effect_blood(void), effect_claw2(void);
WORD  random_byte(WORD mode);
short save_read(short slot);
void  save_write(short slot);
void  credits(WORD track);
void  se_load(BYTE n), se_free(void), se_play(WORD loops, WORD param), se_stop(void), se_fade_out(void);
void  nop_401980(BYTE n), nop_40B360(short n);
extern HGLOBAL g_scn_event, g_scn_text, g_knj;
extern WORD    g_msg_end, g_input_flags;
extern RECT    g_dirty_rect;
extern Pal     g_pal_target[];
extern BYTE    g_pal_shown, g_save_valid, g_41C65C;
extern BYTE   *g_save_cur;
extern State   g_keep_b;
extern BYTE    g_ask_text[];

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8,p_9,p_10,p_11,p_12,p_13,p_14,p_15,p_16,p_17,p_18,p_19,p_20,p_21,p_22,p_23,p_24,p_25,p_26,p_27,p_28,p_29,p_30,p_31,p_32,p_33,p_34,p_35,p_36,p_37;
// FUNCTION 0x40D260
void event_run(void)
{
    extern int q_1;
    BYTE b4;
    extern int q_2;
    BYTE b1;
    BYTE *base;
    BYTE op;
    extern int q_3;
    BYTE *p;
    HGLOBAL h;
    extern int q_5,q_4;
    WORD running;
    extern int q_6;
    State *tmp;
    short k;
    BYTE b3;
    extern int q_7;
    short i;
    extern int q_9,q_8;
    BYTE b2;

    base = (BYTE *)mem_wire(g_scn_event);
    running = 1;
    p = base + g_state.a44;
    while (running) {
        g_state.a44 = p - base;
        op = *p++;
        switch (op) {
        case 0x20:
            running = 0;
            g_msg_end = 1;
            break;
        case 0x21:
            p = text_cmd(p);
            if (g_msg_end)
                running = 0;
            break;
        case 0x22: {
            WORD pos;

            g_state.a44 = ((WORD *)base)[*p + 1];
            event_run();
            pos = p - base;
            pos++;
            p = base + pos;
            break;
        }
        case 0x23:
            wait_ticks(*p++);
            break;
        case 0x24:
            b1 = *p++;
            op = *p++;
            mem_unwire(g_scn_event);
            scn_load(b1, 1);
            base = (BYTE *)mem_wire(g_scn_event);
            g_state.a44 = ((WORD *)base)[op + 1];
            p = base + g_state.a44;
            break;
        case 0x25:
            present_all(&g_dirty_rect);
            p = choice(p);
            if (g_msg_end)
                running = 0;
            break;
        case 0x26:
            wait_confirm();
            break;
        case 0x27:
            g_state.a44 = p - base;
            state_keep_a();
            break;
        case 0x28:
            state_return(1);
            break;
        case 0x30:
            bg_load(*p++);
            break;
        case 0x31:
            bg_restore(*p++);
            break;
        case 0x32:
            bg_free();
            break;
        case 0x33:
            bg_fill(*p++);
            buffer_copy(g_front_buffer, g_back_buffer);
            present_all(0);
            break;
        case 0x34:
            trans_out(*p++);
            break;
        case 0x35:
            cg_load(*p++);
            break;
        case 0x36:
            vis_load(*p++);
            break;
        case 0x37:
            b2 = *p++;
            b1 = *p++;
            chr_load(b2, b1);
            break;
        case 0x38:
            b2 = *p++;
            b1 = *p++;
            switch (b2) {
            case 0:
                if (b1 == 0)
                    trans_cut();
                else
                    trans_half(b1 - 1);
                break;
            case 1:
                if (b1 == 0)
                    trans_lines();
                else
                    trans_lines_half(b1 - 1);
                break;
            case 2:
                if (b1 == 0)
                    trans_a();
                else
                    trans_a_half(b1 - 1);
                break;
            case 3:
                if (b1 == 0)
                    trans_b();
                else
                    trans_b_half(b1 - 1);
                break;
            }
            break;
        case 0x39:
            trans_in(*p++);
            break;
        case 0x3A:
            effect_start(*p++, 1);
            break;
        case 0x3B:
            g_state.flags[102] = *p++;
            break;
        case 0x3C:
            effect_start(*p++, 0);
            break;
        case 0x40:
            p += (char)*p + 1;
            break;
        case 0x41:
            if (g_state.flags[p[0]] == p[1])
                p += (char)p[2];
            p += 3;
            break;
        case 0x42:
            if (g_state.flags[p[0]] != p[1])
                p += (char)p[2];
            p += 3;
            break;
        case 0x43:
            if (g_state.flags[p[0]] > p[1])
                p += (char)p[2];
            p += 3;
            break;
        case 0x44:
            if (g_state.flags[p[0]] < p[1])
                p += (char)p[2];
            p += 3;
            break;
        case 0x45:
            if (g_state.flags[p[0]] >= p[1])
                p += (char)p[2];
            p += 3;
            break;
        case 0x46:
            if (g_state.flags[p[0]] <= p[1])
                p += (char)p[2];
            p += 3;
            break;
        case 0x47:
            if (ask_yesno(g_ask_text))
                p += (char)*p;
            p++;
            break;
        case 0x48:
            if (!ask_yesno(g_ask_text))
                p += (char)*p;
            p++;
            break;
        case 0x49:
            if (g_state.flags[p[0]] & (1 << p[1]))
                p += (char)p[2];
            p += 3;
            break;
        case 0x4A:
            if (g_input_flags & 0x20)
                p += (char)*p;
            p++;
            break;
        case 0x4B:
            g_state.flags[p[0]] = p[1];
            p += 2;
            break;
        case 0x4C:
            g_state.flags[p[0]] += p[1];
            p += 2;
            break;
        case 0x50:
        case 0x51:
            if (g_state.flags[117]) {
                g_state.flags[117] = 0;
                log_add(*p);
                mem_wire(g_front_buffer);
                mem_wire(g_knj);
                text_show(*p, g_state.flags[118], g_state.flags[119]);
                mem_unwire(g_knj);
                mem_unwire(g_front_buffer);
                p++;
            } else if (g_state.flags[120]) {
                g_state.flags[120] = 0;
                log_add(*p);
                mem_wire(g_front_buffer);
                mem_wire(g_knj);
                text_show_wave(*p, g_state.flags[121], g_state.flags[122]);
                mem_unwire(g_knj);
                mem_unwire(g_front_buffer);
                p++;
            } else {
                BYTE *mes;

                b1 = *p++;
                log_add(b1);
                mes = (BYTE *)mem_wire(g_scn_text);
                mes += ((WORD *)mes)[b1 + 1];
                mem_wire(g_front_buffer);
                mem_wire(g_knj);
                script_run(16, 10, mes, 15, 0, 1, 1);
                mem_unwire(g_knj);
                mem_unwire(g_front_buffer);
                mem_unwire(g_scn_text);
                if (g_msg_end)
                    running = 0;
                else if (op == 0x51)
                    trans_cut();
            }
            break;
        case 0x52:
            trans_cut();
            break;
        case 0x60:
            pal_apply();
            break;
        case 0x61:
            pal_black();
            break;
        case 0x62:
            pal_fade_out(*p++);
            break;
        case 0x63:
            pal_fade_in(*p++);
            break;
        case 0x64:
            pal_save();
            break;
        case 0x65:
            pal_restore();
            break;
        case 0x66: {
            short i;

            for (i = 0; i < 16; i++)
                g_pal_target[i].r = g_pal_target[i].g = g_pal_target[i].b = 0xFF;
            pal_apply();
            g_pal_shown = 2;
            break;
        }
        case 0x67:
            pal_white_out(*p++);
            break;
        case 0x68:
            pal_white_in(*p++);
            break;
        case 0x69:
            pal_undim();
            break;
        case 0x6A:
            pal_dim();
            break;
        case 0x6B:
            pal_dim_in(*p++);
            break;
        case 0x6C:
            fade_out(*p++);
            break;
        case 0x80:
            cd_play(*p++);
            break;
        case 0x81:
            cd_pause_mark();
            break;
        case 0x82:
            cd_stop();
            break;
        case 0x83:
            p++;
            break;
        case 0x84:
            p++;
            break;
        case 0x85:
            cd_fade_out();
            break;
        case 0x86:
            cd_wait_end();
            break;
        case 0x87:
            g_state.flags[100] = *p++;
            break;
        case 0x90: {
            short n;

            n = *p++;
            if (n < 0xF0)
                g_state.flags[40 + (short)(n / 8)] |= 1 << (n % 8);
            break;
        }
        case 0x91:
            nop_40C570();
            break;
        case 0x92:
            quake();
            break;
        case 0x93:
            g_state.flags[p[0]] = random_byte(2) * p[1] / 256;
            p += 2;
            break;
        case 0x94: {
            h = mem_alloc(sizeof(State), "save tmp");
            tmp = (State *)mem_lock(h);
            for (i = 0; i < sizeof(State); i++)
                ((BYTE *)tmp)[i] = g_save_cur[i];
            save_read(g_41C65C);
            if (tmp->flags[114] == 1) {
                for (k = 20; k < 128; k++)
                    g_keep_b.flags[k] = tmp->flags[k];
                g_keep_b.flags[113] = 0;
                g_keep_b.flags[103] = 1;
            } else {
                for (k = 20; k < 128; k++)
                    g_keep_b.flags[k] = tmp->flags[k];
                if (g_keep_b.flags[113] != 0xFF)
                    g_keep_b.flags[113]++;
            }
            g_keep_b.flags[114] = 0;
            g_keep_b.flags[40 + g_state.scn_no / 8] |= 1 << (g_state.scn_no % 8);
            save_write(g_41C65C);
            for (i = 0; i < sizeof(State); i++)
                g_save_cur[i] = ((BYTE *)tmp)[i];
            handle_free(&h);
            break;
        }
        case 0x95:
            g_save_valid = 0;
            credits(*p++);
            break;
        case 0x96: {
            short i;

            b1 = *p++;
            b3 = 0;
            for (i = 0; i < 80; i++) {
                if (g_state.flags[90 + (short)(i / 8)] & (1 << (i % 8)))
                    b3++;
            }
            if (b1 < 80)
                g_state.flags[90 + b1 / 8] |= 1 << (b1 % 8);
            b2 = 0;
            for (i = 0; i < 80; i++) {
                if (g_state.flags[90 + (short)(i / 8)] & (1 << (i % 8)))
                    b2++;
            }
            g_state.flags[115] = 0;
            if (b2 == 17 && b3 == 16)
                g_state.flags[115] = 1;
            break;
        }
        case 0x97:
            effect_claw();
            break;
        case 0x98:
            effect_blood();
            break;
        case 0x99:
            effect_claw2();
            break;
        case 0xA0:
            se_load(*p++);
            break;
        case 0xA1:
            se_free();
            break;
        case 0xA2:
            b1 = *p++;
            b2 = *p++;
            se_play(b1, b2 * 20);
            break;
        case 0xA3:
            se_stop();
            break;
        case 0xA4:
            nop_401980(*p++);
            break;
        case 0xA5:
            nop_40B360(*p++);
            break;
        case 0xA6:
            se_fade_out();
            break;
        }
        random_byte(1);
        pump_messages();
    }
    mem_unwire(g_scn_event);
}
