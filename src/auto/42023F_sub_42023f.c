#include <windows.h>

// SYMBOL 0x42012D sub_42012d

int sub_42012d();
extern int pad0, pad1, pad2, pad3, pad4;     // moves the symbols that follow in the compiler's memory

// FUNCTION 0x42023F
int sub_42023f(int a1, int a2)
{
    int a;
    int p;
    int b;
    int c;
    int d;

    a = sub_42012d(a2);
    b = sub_42012d(a1);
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
