#include <windows.h>



// FUNCTION 0x420201
int sub_420201(int a1, int a2, int a3)
{
    int p;

    for (p = 0; p < a3; p++) {
        *(char *)a1 = *(char *)a2;
        a2++;
        a1++;
    }
}
