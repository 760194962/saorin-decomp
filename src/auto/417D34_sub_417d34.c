#include <windows.h>



// FUNCTION 0x417D34
int sub_417d34(int a1, int a2, int a3)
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
