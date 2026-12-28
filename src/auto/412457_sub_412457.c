#include <windows.h>



// FUNCTION 0x412457
int sub_412457(int a1, int a2)
{
    int p;
    int a;

    if (a2) {
        a = *(int *)(a1 + 4);
        if ((unsigned)(GetTickCount() - a) > *(unsigned short *)(a1 + 2)) {
            p = a1 + 14;
            *(short *)(a1 + 10) = *(unsigned short *)(a1 + 10) + 1;
            if (*(unsigned short *)(a1 + 10) >= *(unsigned short *)(a1 + 12)) {
                *(short *)(a1 + 10) = 0;
            }
            *(short *)(a2 + *(unsigned short *)a1 * 2) = *(short *)(p + *(unsigned short *)(a1 + 10) * 2);
            *(int *)(a1 + 4) = GetTickCount();
            return 1;
        }
    }
    return 0;
}
