#include <windows.h>



// FUNCTION 0x412282
int sub_412282(int a1)
{
    *(int *)a1 = 0;
    *(int *)(a1 + 4) = 0;
    *(int *)(a1 + 8) = 0;
    *(int *)(a1 + 12) = 0;
}
