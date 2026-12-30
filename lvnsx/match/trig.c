#include "match3.h"

extern short g_sin_table[];

// FUNCTION 0x40CA20
short sin_deg(short a)
{
    short b, r;

    if (a > 360)
        a -= (WORD)(a - 1) / (WORD)360 * 360;
    b = a;
    if (a > 180)
        b = a - 180;
    if (b > 90)
        b = 180 - b;
    r = g_sin_table[b * 4];
    if (a > 180)
        r = -r;
    return r;
}

// FUNCTION 0x40CA80
short sin_half_deg(short a)
{
    short b, r;

    if (a > 720)
        a -= (WORD)(a - 1) / (WORD)720 * 720;
    b = a;
    if (a > 360)
        b = a - 360;
    if (b > 180)
        b = 360 - b;
    r = g_sin_table[b * 2];
    if (a > 360)
        r = -r;
    return r;
}

// FUNCTION 0x40CAE0
short cos_half_deg(short a)
{
    short b, r;

    a += 180;
    if (a > 720)
        a -= (WORD)(a - 1) / (WORD)720 * 720;
    b = a;
    if (a > 360)
        b = a - 360;
    if (b > 180)
        b = 360 - b;
    r = g_sin_table[b * 2];
    if (a > 360)
        r = -r;
    return r;
}
