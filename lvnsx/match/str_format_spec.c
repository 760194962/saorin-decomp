/* The two inner parts of str_format; the rest is shared with LVNS3 */
#include "match.h"

#define PUT_WORD(w)                         \
    *(WORD *)(out + g_fmt_out_pos) = (w);   \
    g_fmt_out_pos += 2;

/* One % specification: flags ! - L, a width, then C, S, D or X */

extern BYTE *g_fmt_va;
extern BYTE g_fmt_ascii_digits[];
extern char g_fmt_digits[];
extern WORD g_fmt_fw_digits[];
extern short g_fmt_in_pos;
extern short g_fmt_out_pos;
void  str_format_spec(char *out, char *fmt);
void  str_format_str(char *out, char *s, int width, short flags);
void  str_format_int(char *out, short count, int width, short flags);
extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8,p_9,p_10,p_11,p_12,p_13,p_14,p_15,p_16,p_17,p_18,p_19,p_20,p_21,p_22,p_23,p_24,p_25,p_26,p_27,p_28,p_29,p_30,p_31,p_32,p_33,p_34,p_35,p_36,p_37,p_38,p_39,p_40,p_41,p_42,p_43,p_44,p_45,p_46,p_47,p_48,p_49,p_50,p_51,p_52,p_53,p_54,p_55,p_56,p_57,p_58,p_59,p_60,p_61;

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8,p_9,p_10,p_11,p_12,p_13,p_14,p_15,p_16,p_17,p_18,p_19,p_20,p_21,p_22,p_23,p_24,p_25,p_26,p_27,p_28,p_29,p_30,p_31,p_32,p_33,p_34,p_35,p_36,p_37,p_38,p_39,p_40,p_41,p_42,p_43,p_44,p_45,p_46,p_47,p_48,p_49,p_50,p_51,p_52,p_53,p_54,p_55,p_56,p_57,p_58,p_59,p_60,p_61,p_62,p_63,p_64,p_65,p_66,p_67,p_68;
// FUNCTION 0x4080C0
void str_format_spec(char *out, char *fmt)
{
    extern int q_1;
    short count;
    short flags;
    int width;
    extern int q_2;
    short c;
    extern int q_4,q_3;
    short base;

    flags = 0;
    width = -1;
    for (;;) {
        c = (BYTE)fmt[g_fmt_in_pos++];
        if (c > 0x60)
            c -= 0x20;
        if (c == 'C') {
            out[g_fmt_out_pos++] = *g_fmt_va;
            g_fmt_va += 4;
            return;
        }
        if (c == 'S') {
            str_format_str(out, *(char **)g_fmt_va, width, flags);
            g_fmt_va += 4;
            return;
        }
        if (c == '!') {
            flags |= 1;
        } else if (c == '-') {
            flags |= 2;
        } else if (c == 'L') {
            flags |= 4;
        } else if (c >= '0' && c <= '9') {
            if (c == '0')
                flags |= 8;
            width = c - '0';
            for (;;) {
                c = (BYTE)fmt[g_fmt_in_pos++];
                if (c < '0' || c > '9')
                    break;
                width = width * 10 + c - '0';
            }
            g_fmt_in_pos--;
        } else if (c == 'D' || c == 'X') {
            base = c == 'D' ? 10 : 16;
            flags |= 4;
            if (flags & 4) {
                DWORD n, q;

                n = *(DWORD *)g_fmt_va;
                count = 0;
                for (;;) {
                    q = n / base;
                    g_fmt_digits[count++] = (char)(n - q * base);
                    if (q == 0)
                        break;
                    n = q;
                }
                str_format_int(out, count, width, flags);
                g_fmt_va += 4;
            } else {
                WORD n, q;

                n = *(WORD *)g_fmt_va;
                count = 0;
                for (;;) {
                    q = n / base;
                    g_fmt_digits[count++] = (char)(n - q * base);
                    if (q == 0)
                        break;
                    n = q;
                }
                str_format_int(out, count, width, flags);
                g_fmt_va += 2;
            }
            return;
        }
    }
}
