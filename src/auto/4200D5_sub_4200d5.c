#include <windows.h>


extern int pad0, pad1, pad2, pad3, pad4, pad5, pad6, pad7, pad8;     // moves the symbols that follow in the compiler's memory

// FUNCTION 0x4200D5
int sub_4200d5(int a1)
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
