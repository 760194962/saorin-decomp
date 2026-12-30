/* The two inner parts of str_format; the rest is shared with LVNS3 */
#include "match.h"

extern BYTE *g_fmt_va;
extern BYTE g_fmt_ascii_digits[];
extern char g_fmt_digits[];
extern WORD g_fmt_fw_digits[];
extern short g_fmt_in_pos;
extern short g_fmt_out_pos;

void  str_format_spec(char *out, char *fmt);
void  str_format_str(char *out, char *s, int width, short flags);
void  str_format_int(char *out, short count, int width, short flags);

#define PUT_WORD(w)                         \
    *(WORD *)(out + g_fmt_out_pos) = (w);   \
    g_fmt_out_pos += 2;

// FUNCTION 0x408470
void str_format_int(char *out, short count, int width, short flags)
{
    short i, c;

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
