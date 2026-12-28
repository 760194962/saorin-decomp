#include <windows.h>



// FUNCTION 0x417E1A
int sub_417e1a(int a1)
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
