#include <windows.h>

// SYMBOL 0x42012D sub_42012d

int sub_42012d();

// FUNCTION 0x4201AC
int str_copy(int a1, int a2)
{
    int p;
    int a;

    p = sub_42012d(a2);
    for (a = 0; a < p; a++) {
        *(char *)a1 = *(char *)a2;
        a2++;
        a1++;
    }
    return p;
}
