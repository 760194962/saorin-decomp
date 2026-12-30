#include "match.h"

extern HGLOBAL g_knj;
extern WORD    g_msg_end;

void log_add(BYTE n);
void mem_wire(HGLOBAL h), mem_unwire(HGLOBAL h);
void text_show(WORD no, WORD a, WORD b);
void text_show_wave(WORD no, WORD a, WORD b);

/* One command of a scenario's text part: 0 = end, 1 = show text `no`, 2 = the same with the wavy effect.
 * Returns the position after it. */
// FUNCTION 0x408660
BYTE *text_cmd(BYTE *p)
{
    switch (*p++) {
    case 0:
        g_msg_end = 1;
        break;
    case 1:
        log_add(*p);
        mem_wire(g_front_buffer);
        mem_wire(g_knj);
        text_show(p[0], p[1], p[2]);
        mem_unwire(g_knj);
        mem_unwire(g_front_buffer);
        p += 3;
        break;
    case 2:
        log_add(*p);
        mem_wire(g_front_buffer);
        mem_wire(g_knj);
        text_show_wave(p[0], p[1], p[2]);
        mem_unwire(g_knj);
        mem_unwire(g_front_buffer);
        p += 3;
        break;
    }
    return p;
}
