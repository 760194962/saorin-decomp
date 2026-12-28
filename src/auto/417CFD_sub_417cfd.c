#include <windows.h>



// FUNCTION 0x417CFD
int sub_417cfd(int a1, int a2)
{
    a1 = (unsigned)(a2 * a1) / 100;
    if (!a1) {
        a1 = 1;
    }
    return a1;
}
