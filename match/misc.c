#include <windows.h>

extern int pad0;     // moves the symbols that follow in the compiler's memory

int time_get();

extern unsigned char g_sin[];
extern int g_hwnd;
extern int g_rnd;
extern int g_rnd_hour;
extern int g_rnd_min;
extern int g_rnd_sec;
extern int g_rnd_msec;

// FUNCTION 0x417820
int isin(int a1)
{
    int p;
    int a;

    while (a1 > 360) {
        a1 -= 360;
    }
    p = a1;
    if (p > 180) {
        p -= 180;
    }
    if (p > 90) {
        p = 180 - p;
    }
    a = g_sin[p] * 128;
    if (a1 > 180) {
        a = -a;
    }
    return a;
}

// FUNCTION 0x4178A4
int icos(int a1)
{
    int p;
    int a;

    a1 += 90;
    while (a1 > 360) {
        a1 -= 360;
    }
    p = a1;
    if (p > 180) {
        p -= 180;
    }
    if (p > 90) {
        p = 180 - p;
    }
    a = g_sin[p] * 128;
    if (a1 > 180) {
        a = -a;
    }
    return a;
}

// FUNCTION 0x41792C
int set_cursor_pos(int a1, int a2)
{
    int p;
    int a;

    a = a1;
    p = a2;
    ClientToScreen(g_hwnd, (int)&a);
    if (SetCursorPos(a, p) == 1) {
        return 0;
    }
    return 1;
}

// FUNCTION 0x41797E
int rnd(int a1)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;

    if (a1 == 2) {
        if (g_rnd & 1) {
            g_rnd >>= 1;
            g_rnd = g_rnd * 33;
        } else {
            g_rnd >>= 2;
            g_rnd = g_rnd * 33;
        }
    } else {
        time_get((int)&b, (int)&p, (int)&a, (int)&d, (int)&g_rnd_hour, (int)&g_rnd_min, (int)&g_rnd_sec, (int)&g_rnd_msec);
        if (!a1) {
            g_rnd = g_rnd_msec + g_rnd_msec % 33 + g_rnd_sec + g_rnd_min + g_rnd_hour;
            g_rnd <<= 8;
            g_rnd = g_rnd_msec + g_rnd_msec % 33 + g_rnd_sec + g_rnd_min + g_rnd_hour;
            g_rnd <<= 8;
            g_rnd = g_rnd_msec + g_rnd_msec % 33 + g_rnd_sec + g_rnd_min + g_rnd_hour;
            g_rnd <<= 8;
            g_rnd = g_rnd_msec + g_rnd_msec % 33 + g_rnd_sec + g_rnd_min + g_rnd_hour;
        }
        if (a1 == 1) {
            c = g_rnd_sec + g_rnd_min + g_rnd_hour;
            e = g_rnd_sec + g_rnd_msec % 33 + g_rnd_min;
            g_rnd += c;
            g_rnd ^= c;
            g_rnd += e;
            c <<= 8;
            e <<= 8;
            g_rnd += c;
            g_rnd ^= c;
            g_rnd += e;
            c <<= 8;
            e <<= 8;
            g_rnd += c;
            g_rnd ^= c;
            g_rnd += e;
            c <<= 8;
            e <<= 8;
            g_rnd += c;
            g_rnd ^= c;
            g_rnd += e;
        }
    }
    if (!g_rnd) {
        g_rnd += (g_rnd_sec + g_rnd_min + g_rnd_hour + 6254) * 33;
    }
    return g_rnd;
}

// FUNCTION 0x417BCD
int rnd_bits(int a1)
{
    int p;
    int a;

    p = 0;
    for (a = 0; (unsigned)a < a1; a++) {
        p += rnd(2) & 1;
    }
    return p;
}

// FUNCTION 0x417C1A
int wait_input(void)
{
    int p[7];

    while (PeekMessageA((int)p, g_hwnd, 0, 0, 1)) {
    }
    while (!GetInputState()) {
    }
    while (PeekMessageA((int)p, g_hwnd, 0, 0, 1)) {
    }
    while (!GetInputState()) {
    }
}

// FUNCTION 0x417C94
int swap(int a1, int a2)
{
    int p;

    p = *(int *)a1;
    *(int *)a1 = *(int *)a2;
    *(int *)a2 = p;
}

// FUNCTION 0x417CBC
int iabs(int a1)
{
    return (a1 > 0 ? a1 : -a1);
}

// FUNCTION 0x417CD4
int sign(int a1)
{
    return a1 >= 0 ? 1 : -1;
}

// FUNCTION 0x417CFD
int percent(int a1, int a2)
{
    a1 = (unsigned)(a2 * a1) / 100;
    if (!a1) {
        a1 = 1;
    }
    return a1;
}

// FUNCTION 0x417D34
int sub_min(int a1, int a2, int a3)
{
    if ((unsigned)a2 > a1) {
        a1 = a3;
    } else {
        a1 -= a2;
        if ((unsigned)a3 > a1) {
            a1 = a3;
        }
    }
    return a1;
}

// FUNCTION 0x417D7A
int add_max(int a1, int a2, int a3)
{
    a1 += a2;
    if ((unsigned)a3 < a1) {
        a1 = a3;
    }
    return a1;
}

// FUNCTION 0x417DA5
int mem_clear(int a1, int a2)
{
    __asm {
            pushf
            cld
            mov edi, dword ptr a1
            mov ecx, dword ptr a2
            mov ebx, ecx
            shr ecx, 2
            and ebx, 3
            xor eax, eax
            cmp ecx, 0
            je A_417dca
        A_417dc7:
            stosd
            loop A_417dc7
        A_417dca:
            cmp ebx, 0
            je A_417dd8
            mov ecx, ebx
        A_417dd5:
            stosb
            loop A_417dd5
        A_417dd8:
            popf
    }
}

// FUNCTION 0x417DDF
int mem_copy(int a1, int a2, int a3)
{
    __asm {
            pushf
            cld
            mov esi, dword ptr a2
            mov edi, dword ptr a1
            mov ecx, dword ptr a3
            mov ebx, ecx
            shr ecx, 2
            and ebx, 3
            cmp ecx, 0
            je A_417e05
        A_417e02:
            movsd
            loop A_417e02
        A_417e05:
            cmp ebx, 0
            je A_417e13
            mov ecx, ebx
        A_417e10:
            movsb
            loop A_417e10
        A_417e13:
            popf
    }
}

// FUNCTION 0x417E1A
int str_to_int(int a1)
{
    int p;
    int a;

    p = 0;
    if (!*(unsigned char *)a1) {
        return 0;
    }
    while (1) {
        a = *(unsigned char *)a1;
        if (!a) {
            break;
        }
        if ((unsigned)a >= 48 && (unsigned)a <= 57) {
            a -= 48;
        } else {
            return 0;
        }
        a1++;
        p = p * 5 * 2;
        p += a;
    }
    return p;
}

// FUNCTION 0x417EA3
int int_to_str(int a1, int a2)
{
    char p[20];
    int a;
    int b;

    a = 0;
    while (1) {
        p[a] = (unsigned)a1 % 10 + 48;
        a++;
        a1 = (unsigned)a1 / 10;
        if (!a1) {
            break;
        }
    }
    for (b = a; b > 0; b--) {
        *(char *)a2 = *((char *)&a + b + 3);
        a2++;
    }
    *(char *)a2 = 0;
}
