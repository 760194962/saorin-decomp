#include <windows.h>



// FUNCTION 0x4120DE
int sub_4120de(int a1)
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
    if (*(int *)(a1 + 16)) {
        GlobalUnlock(*(int *)(a1 + 16));
        GlobalFree(*(int *)(a1 + 16));
        *(int *)(a1 + 16) = 0;
        *(int *)(a1 + 20) = 0;
    }
    if (*(int *)(a1 + 24)) {
        GlobalUnlock(*(int *)(a1 + 24));
        GlobalFree(*(int *)(a1 + 24));
        *(int *)(a1 + 24) = 0;
        *(int *)(a1 + 28) = 0;
    }
    if (*(int *)(a1 + 32)) {
        GlobalUnlock(*(int *)(a1 + 32));
        GlobalFree(*(int *)(a1 + 32));
        *(int *)(a1 + 32) = 0;
        *(int *)(a1 + 36) = 0;
    }
    if (*(int *)(a1 + 40)) {
        GlobalUnlock(*(int *)(a1 + 40));
        GlobalFree(*(int *)(a1 + 40));
        *(int *)(a1 + 40) = 0;
        *(int *)(a1 + 44) = 0;
    }
    if (*(int *)(a1 + 48)) {
        GlobalUnlock(*(int *)(a1 + 48));
        GlobalFree(*(int *)(a1 + 48));
        *(int *)(a1 + 48) = 0;
        *(int *)(a1 + 52) = 0;
    }
}
