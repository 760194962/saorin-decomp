#include <windows.h>

extern int pad0, pad1, pad2, pad3, pad4, pad5, pad6, pad7, pad8, pad9, pad10;     // moves the symbols that follow in the compiler's memory

static int printf_arg(int a1, int a2);
static int printf_int(int a1, int a2, int a3, int a4);
static int printf_str(int a1, int a2, int a3, int a4);
static int str_width(int a1);

extern int g_kana_mode;
extern short g_kana_hiragana[];
extern short g_kana_katakana[];
extern int g_printf_args;
extern int g_printf_out;
extern int g_printf_in;
extern char g_printf_digit[];
extern unsigned char g_digit_char[];
extern short g_digit_wide[];
extern short g_overflow_wide;

// FUNCTION 0x41F7D0
int str_printf(int a1, int a2, int a3)
{
    int p;

    g_kana_mode = 0;
    g_printf_args = (int)&a3;
    g_printf_in = 0;
    g_printf_out = g_printf_in;
    while (1) {
        p = *(unsigned char *)(g_printf_in + a2);
        g_printf_in++;
        if (!p) {
            break;
        }
        if (p == 94) {
            p = *(unsigned char *)(g_printf_in + a2);
            g_printf_in++;
            *(char *)(g_printf_out + a1) = *(char *)&p;
            g_printf_out++;
        } else if (p == 37) {
            printf_arg(a1, a2);
        } else if (p == 38) {
            g_kana_mode = 0;
        } else if (p == 64) {
            g_kana_mode = 1;
        } else if (p == 35) {
            g_kana_mode = 2;
        } else if (p < 128) {
            *(char *)(g_printf_out + a1) = *(char *)&p;
            g_printf_out++;
        } else if (p >= 160 && p <= 223) {
            switch (g_kana_mode) {
            case 0:
                *(char *)(g_printf_out + a1) = *(char *)&p;
                g_printf_out++;
                break;
            case 1:
                p = (p - 160) * 2;
                *(short *)(g_printf_out + a1) = *(short *)((char *)g_kana_katakana + p);
                g_printf_out += 2;
                break;
            case 2:
                p = (p - 160) * 2;
                *(short *)(g_printf_out + a1) = *(short *)((char *)g_kana_hiragana + p);
                g_printf_out += 2;
                break;
            }
        } else {
            *(char *)(g_printf_out + a1) = *(char *)&p;
            g_printf_out++;
            *(char *)(g_printf_out + a1) = *(char *)(g_printf_in + a2);
            g_printf_in++;
            g_printf_out++;
        }
    }
    *(char *)(g_printf_out + a1) = 0;
}

// FUNCTION 0x41FA0B
static int printf_arg(int a1, int a2)
{
    int p;
    int b;
    int c;
    int d;
    int e;
    int a;
    int f;

    p = 0;
    d = -1;
    while (1) {
        b = *(unsigned char *)(g_printf_in + a2);
        g_printf_in++;
        if (b > 96) {
            b -= 32;
        }
        if (b == 67) {
            *(char *)(g_printf_out + a1) = *(char *)g_printf_args;
            g_printf_out++;
            g_printf_args += 4;
            return;
        } else if (b == 83) {
            printf_str(a1, *(int *)g_printf_args, d, p);
            g_printf_args += 4;
            return;
        } else if (b == 33) {
            p |= 1;
        } else if (b == 45) {
            p |= 2;
        } else if (b >= 48 && b <= 57) {
            if (b == 48) {
                p |= 8;
            }
            d = b - 48;
            while (1) {
                b = *(unsigned char *)(g_printf_in + a2);
                g_printf_in++;
                if (b < 48 || b > 57) {
                    break;
                }
                d = d * 5 * 2 + b - 48;
            }
            g_printf_in--;
        } else if (b == 68 || b == 88) {
            if (b == 68) {
                a = 10;
            } else {
                a = 16;
            }
            f = *(int *)g_printf_args;
            c = 0;
            while (1) {
                e = (unsigned)f / a;
                g_printf_digit[c] = f - a * e;
                c++;
                if (!e) {
                    break;
                }
                f = e;
            }
            printf_int(a1, c, d, p);
            g_printf_args += 4;
            return;
        }
    }
}

// FUNCTION 0x41FBFF
static int printf_str(int a1, int a2, int a3, int a4)
{
    int c;
    int p;
    int a;
    int b;

    p = g_printf_out;
    b = str_width(a2);
    if (!(a4 & 2)) {
        for (c = b; c < a3; c++) {
            *(char *)(g_printf_out + a1) = 32;
            g_printf_out++;
        }
    }
    while (1) {
        a = *(unsigned char *)a2;
        a2++;
        if (!a) {
            break;
        }
        if (a < 128) {
            *(char *)(g_printf_out + a1) = *(char *)&a;
            g_printf_out++;
        } else if (a >= 160 && a <= 223) {
            switch (g_kana_mode) {
            case 0:
                *(char *)(g_printf_out + a1) = *(char *)&a;
                g_printf_out++;
                break;
            case 1:
                a = (a - 160) * 2;
                *(short *)(g_printf_out + a1) = *(short *)((char *)g_kana_katakana + a);
                g_printf_out += 2;
                break;
            case 2:
                a = (a - 160) * 2;
                *(short *)(g_printf_out + a1) = *(short *)((char *)g_kana_hiragana + a);
                g_printf_out += 2;
                break;
            }
        } else {
            *(char *)(g_printf_out + a1) = *(char *)&a;
            g_printf_out++;
            *(char *)(g_printf_out + a1) = *(char *)a2;
            a2++;
            g_printf_out++;
        }
        if (a3 > 0 && g_printf_out - p >= a3) {
            break;
        }
    }
    if (a4 & 2) {
        for (c = b; c < a3; c++) {
            *(char *)(g_printf_out + a1) = 32;
            g_printf_out++;
        }
    }
}

// FUNCTION 0x41FDFF
static int str_width(int a1)
{
    int p;
    int a;

    a = 0;
    while (1) {
        p = *(unsigned char *)a1;
        a1++;
        if (!p) {
            break;
        }
        if (p < 128) {
            a++;
        } else if (p >= 160 && p <= 223) {
            if (!g_kana_mode) {
                a++;
            } else {
                a += 2;
            }
        } else {
            a += 2;
            a1++;
        }
    }
    return a;
}

// FUNCTION 0x41FE91
static int printf_int(int a1, int a2, int a3, int a4)
{
    int p;
    int a;

    if (a3 != -1 && a3 < a2) {
        if (a4 & 1) {
            for (a = 0; a < a3; a++) {
                *(short *)(g_printf_out + a1) = g_overflow_wide;
                g_printf_out += 2;
            }
        } else {
            for (a = 0; a < a3; a++) {
                *(char *)(g_printf_out + a1) = 45;
                g_printf_out++;
            }
        }
        return;
    }
    if (!(a4 & 2)) {
        if (a4 & 8) {
            p = 0;
        } else {
            p = 17;
        }
        if (a4 & 1) {
            for (a = a2; a < a3; a++) {
                *(short *)(g_printf_out + a1) = g_digit_wide[p];
                g_printf_out += 2;
            }
        } else {
            p = g_digit_char[p];
            for (a = a2; a < a3; a++) {
                *(char *)(g_printf_out + a1) = *(char *)&p;
                g_printf_out++;
            }
        }
    }
    for (a = a2 - 1; a >= 0; a--) {
        p = g_printf_digit[a];
        if (a4 & 1) {
            *(short *)(g_printf_out + a1) = g_digit_wide[p];
            g_printf_out += 2;
        } else {
            *(char *)(g_printf_out + a1) = g_digit_char[p];
            g_printf_out++;
        }
    }
    if (a4 & 2) {
        for (a = a2; a < a3; a++) {
            *(char *)(g_printf_out + a1) = 32;
            g_printf_out++;
        }
        if (a4 & 1) {
            for (a = a2; a < a3; a++) {
                *(char *)(g_printf_out + a1) = 32;
                g_printf_out++;
            }
        }
    }
}

extern int pad11, pad12, pad13, pad14, pad15, pad16;     // moves the symbols that follow in the compiler's memory
// FUNCTION 0x4200D5
int str_get_int(int a1)
{
    int a;
    int p;

    a = 0;
    while (1) {
        p = *(unsigned char *)a1;
        a1++;
        if (p < 48 || p > 57) {
            break;
        }
        a = a * 10 + (p - 48);
    }
    return a;
}

// FUNCTION 0x42012D
int str_size(int a1)
{
    int p;
    int a;

    a = 0;
    while (1) {
        p = *(unsigned char *)a1;
        a1++;
        if (!p) {
            a++;
            break;
        }
        if (p < 128) {
            a++;
        } else if (p >= 160 && p <= 223) {
            a++;
        } else {
            a += 2;
            a1++;
        }
    }
    return a;
}

// FUNCTION 0x4201AC
int str_copy(int a1, int a2)
{
    int p;
    int a;

    p = str_size(a2);
    for (a = 0; a < p; a++) {
        *(char *)a1 = *(char *)a2;
        a2++;
        a1++;
    }
    return p;
}

// FUNCTION 0x420201
int str_copy_n(int a1, int a2, int a3)
{
    int p;

    for (p = 0; p < a3; p++) {
        *(char *)a1 = *(char *)a2;
        a2++;
        a1++;
    }
}

extern int pad17, pad18, pad19, pad20, pad21, pad22, pad23;     // moves the symbols that follow in the compiler's memory
// FUNCTION 0x42023F
int str_differs(int a1, int a2)
{
    int a;
    int p;
    int b;
    int c;
    int d;

    a = str_size(a2);
    b = str_size(a1);
    if (b != a) {
        return 1;
    }
    for (p = 0; p < a; p++) {
        c = a1;
        a1++;
        d = a2;
        a2++;
        if (*(unsigned char *)c != *(unsigned char *)d) {
            return 1;
        }
    }
    return 0;
}
