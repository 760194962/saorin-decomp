#include <windows.h>



// FUNCTION 0x428025
int sub_428025(int a1, int a2)
{
    unsigned char p;
    int a;

    a = 0;
    *(int *)a2 = 0;
    while (1) {
        p = *(char *)a1;
        a1++;
        if (p < 48 || p > 57) {
            break;
        }
        a++;
        *(int *)a2 = *(int *)a2 * 10 + (p - 48);
    }
    return a;
}
