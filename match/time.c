#include <windows.h>

extern int pad0, pad1, pad2, pad3, pad4, pad5, pad6, pad7, pad8;     // moves the symbols that follow in the compiler's memory

int str_printf();

extern int g_day_name[];
extern int g_month_name[];
extern char g_hour_name[];
extern int g_timer1;
extern int g_timer2;

// FUNCTION 0x41BCF0
int time_to_str(int a1)
{
    int p;
    int a;
    int b;
    int c;

    GetSystemTime((int)&c);
    str_printf(a1, "%d %s %d (%s) %02d:%02d:%02d", c & 65535, g_month_name[*(unsigned short *)((char *)&c + 2)], *(unsigned short *)((char *)&b + 2), g_day_name[b & 65535], g_hour_name[a & 65535], *(unsigned short *)((char *)&a + 2), p & 65535);
}

// FUNCTION 0x41BD67
int time_get(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;

    GetSystemTime((int)&d);
    *(int *)a4 = c & 65535;
    *(int *)a5 = ((b & 65535) + 9) % 24;
    *(int *)a6 = *(unsigned short *)((char *)&b + 2);
    *(int *)a7 = a & 65535;
    *(int *)a8 = *(unsigned short *)((char *)&a + 2);
    if ((b & 65535) < 15) {
        e = *(unsigned short *)((char *)&c + 2);
    } else {
        e = *(unsigned short *)((char *)&c + 2) + 1;
    }
    p = *(unsigned short *)((char *)&d + 2);
    f = d & 65535;
    if (p == 1 || (p == 3 || (p == 5 || (p == 7 || (p == 8 || (p == 10 || p == 12)))))) {
        if (e == 32) {
            e = 1;
            p++;
        }
    } else if (p == 2) {
        if (!(f % 4)) {
            if (e == 30) {
                e = 1;
                p++;
            }
        } else if (e == 29) {
            e = 1;
            p++;
        }
    } else if (e == 31) {
        e = 1;
        p++;
    }
    if (p == 13) {
        p = 1;
    }
    *(int *)a3 = e;
    *(int *)a2 = p;
    *(int *)a1 = f;
}

// FUNCTION 0x41BEF1
int timer_start(int a1)
{
    *(int *)a1 = GetTickCount();
}

// FUNCTION 0x41BF07
int timer_passed(int a1, int a2)
{
    int p;

    p = GetTickCount();
    if ((unsigned)a1 > p) {
        return 1;
    }
    if ((unsigned)(a2 + a1) < p) {
        return 1;
    }
    return 0;
}

// FUNCTION 0x41BF54
int timer1_start(void)
{
    g_timer1 = GetTickCount();
}

// FUNCTION 0x41BF6A
int timer2_start(void)
{
    g_timer2 = GetTickCount();
}

// FUNCTION 0x41BF80
int timer1_get(void)
{
    int p;

    p = GetTickCount();
    return p - g_timer1;
}

// FUNCTION 0x41BFA5
int timer2_get(void)
{
    int p;

    p = GetTickCount();
    return p - g_timer2;
}
