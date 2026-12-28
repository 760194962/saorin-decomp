#include <windows.h>


extern int pad0, pad1, pad2, pad3, pad4, pad5, pad6, pad7, pad8, pad9, pad10;     // moves the symbols that follow in the compiler's memory

// FUNCTION 0x41BF07
int sub_41bf07(int a1, int a2)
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
