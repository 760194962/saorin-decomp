#include <windows.h>



// FUNCTION 0x4123DA
int sub_4123da(int a1)
{
    if (*(int *)a1) {
        GlobalUnlock(*(int *)a1);
        GlobalFree(*(int *)a1);
        *(int *)a1 = 0;
        *(int *)(a1 + 4) = 0;
    }
    if (*(int *)(a1 + 8)) {
        GlobalUnlock(*(int *)(a1 + 8));
        GlobalFree(*(int *)(a1 + 8));
        *(int *)(a1 + 8) = 0;
        *(int *)(a1 + 12) = 0;
    }
}
