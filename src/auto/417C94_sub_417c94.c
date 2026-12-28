#include <windows.h>



// FUNCTION 0x417C94
int sub_417c94(int a1, int a2)
{
    int p;

    p = *(int *)a1;
    *(int *)a1 = *(int *)a2;
    *(int *)a2 = p;
}
