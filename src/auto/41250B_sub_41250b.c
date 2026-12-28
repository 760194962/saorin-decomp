#include <windows.h>

// SYMBOL 0x41259D sub_41259d

int sub_41259d();

// FUNCTION 0x41250B
int sub_41250b(int a1, int a2, int a3, int a4)
{
    int p;
    int a;
    int b;
    int c;
    int d;

    if (a4) {
        a1 += 2;
        d = *(unsigned short *)a1;
        a1 += 2;
        a = *(unsigned short *)a1;
        a1 += 2;
        p = a4;
        b = *(unsigned short *)p;
        p += 2;
        c = *(unsigned short *)p;
        p += 2;
        sub_41259d(d, a, a1, 0, 0, d, a, p, a2, a3, b, c);
    }
}
