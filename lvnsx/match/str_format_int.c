/* The two inner parts of str_format; the rest is shared with LVNS3 */
#include "match.h"

#define PUT_WORD(w)                         \
    *(WORD *)(out + g_fmt_out_pos) = (w);   \
    g_fmt_out_pos += 2;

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
// FUNCTION 0x408470
void str_format_int(char *out, short count, int width, short flags)
{
    short i;
    extern int q_5,q_4,q_3,q_2,q_1;
    short c;

    if (width != -1 && count > width) {
        if (flags & 1) {
            for (i = 0; i < width; i++) {
                PUT_WORD(g_fmt_fw_digits[16])
            }
        } else {
            for (i = 0; i < width; i++)
                out[g_fmt_out_pos++] = '-';
        }
        return;
    }
    if (!(flags & 2)) {
        c = (flags & 8) ? 0 : 17;
        if (flags & 1) {
            for (i = count; i < width; i++) {
                PUT_WORD(g_fmt_fw_digits[c])
            }
        } else {
            c = g_fmt_ascii_digits[c];
            for (i = count; i < width; i++)
                out[g_fmt_out_pos++] = (char)c;
        }
    }
    for (i = count - 1; i >= 0; i--) {
        c = g_fmt_digits[i];
        if (flags & 1) {
            PUT_WORD(g_fmt_fw_digits[c])
        } else {
            out[g_fmt_out_pos++] = g_fmt_ascii_digits[c];
        }
    }
    if (flags & 2) {
        for (i = count; i < width; i++)
            out[g_fmt_out_pos++] = ' ';
        if (flags & 1) {
            for (i = count; i < width; i++)
                out[g_fmt_out_pos++] = ' ';
        }
    }
}
