#include <windows.h>



// FUNCTION 0x42012D
int sub_42012d(int a1)
{
    int p;
    int a;

    a = 0;
    while (1) {
        p = *(unsigned char *)a1;
        a1++;
        if (!p) {
            a++;
            break;
        }
        if (p < 128) {
            a++;
        } else if (p >= 160 && p <= 223) {
            a++;
        } else {
            a += 2;
            a1++;
        }
    }
    return a;
}
