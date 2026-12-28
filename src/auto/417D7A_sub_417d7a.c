#include <windows.h>



// FUNCTION 0x417D7A
int sub_417d7a(int a1, int a2, int a3)
{
    a1 += a2;
    if ((unsigned)a3 < a1) {
        a1 = a3;
    }
    return a1;
}
