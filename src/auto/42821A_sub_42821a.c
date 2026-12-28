#include <windows.h>

// SYMBOL 0x4283C7 sub_4283c7
// SYMBOL 0x4289A4 sub_4289a4

int sub_4283c7();
int sub_4289a4();
extern int pad0, pad1, pad2;     // moves the symbols that follow in the compiler's memory

// FUNCTION 0x42821A
int sub_42821a(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    int p;
    int a;
    int b;

    p = sub_4283c7(a1);
    if (!p) {
        return;
    }
    a = *(unsigned short *)p;
    b = *(unsigned short *)(p + 2);
    if (a1 == 33090 || a1 == 33089) {
        a2++;
    } else if (a4 > a) {
        a2 += a4 - a >> 1;
    }
    if (a1 == 33090 || (a1 == 33089 || (a1 == 33439 || (a1 == 33441 || (a1 == 33443 || (a1 == 33445 || (a1 == 33447 || (a1 == 33505 || (a1 == 33507 || (a1 == 33509 || a1 == 33473)))))))))) {
        if (a4 > b) {
            a3 += a4 - b;
        }
    } else if (a4 > b) {
        a3 += a4 - b >> 1;
    }
    if (*(unsigned char *)&a6) {
        sub_4289a4(a2 + 1, a3, 0, 0, p, a6, a7);
        sub_4289a4(a2, a3 + 1, 0, 0, p, a6, a7);
    }
    sub_4289a4(a2, a3, 0, 0, p, a5, a7);
}
