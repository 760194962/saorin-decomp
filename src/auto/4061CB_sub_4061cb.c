#include <windows.h>



// FUNCTION 0x4061CB
int sub_4061cb(int a1, int a2)
{
    int p;
    int b;
    int d;
    int e;
    int a;
    int c;
    int f;
    int g;

    e = a1;
    if (!a1) {
        *(int *)a2 = a1;
        return 0;
    }
    p = *(int *)e;
    e += 4;
    c = *(int *)e;
    e += 4;
    d = *(int *)e;
    e += 4;
    if (p != 0x46464952) {
        *(int *)a2 = a1;
        return 0;
    }
    if (d != 0x45564157) {
        *(int *)a2 = a1;
        return 0;
    }
    a = c + e - 4;
    b = 0;
    f = 0;
    g = 0;
    while ((unsigned)a > e) {
        d = *(int *)e;
        e += 4;
        c = *(int *)e;
        e += 4;
        switch (d) {
        case 0x20746d66:
            if (!b && (unsigned)c >= 14) {
                b = e;
            }
            break;
        case 0x61746164:
            if (!f && !g) {
                f = e;
                g = c;
            }
            break;
        }
        if (f && (g && b)) {
            *(int *)a2 = f;
            return g;
        }
        e += c + 1 & ~1;
    }
    *(int *)a2 = a1;
    return 0;
}
