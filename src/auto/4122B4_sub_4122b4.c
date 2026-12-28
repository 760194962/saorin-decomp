#include <windows.h>

// SYMBOL 0x401F50 path_set_ext
// SYMBOL 0x401FB4 sub_401fb4
// SYMBOL 0x4021A4 sub_4021a4
// SYMBOL 0x40FA8A sub_40fa8a

int path_set_ext();
int sub_401fb4();
int sub_4021a4();
int sub_40fa8a();

// FUNCTION 0x4122B4
int sub_4122b4(int a1, int a2, int a3)
{
    if (a2 && sub_401fb4(a2, 0, 0)) {
        if (*(int *)a1) {
            GlobalUnlock(*(int *)a1);
            GlobalFree(*(int *)a1);
            *(int *)a1 = 0;
            *(int *)(a1 + 4) = 0;
        }
        sub_4021a4(a2, a1);
        *(int *)(a1 + 4) = GlobalLock(*(int *)a1);
    }
    if (a3 && sub_401fb4(a3, 0, 0)) {
        if (*(int *)(a1 + 8)) {
            GlobalUnlock(*(int *)(a1 + 8));
            GlobalFree(*(int *)(a1 + 8));
            *(int *)(a1 + 8) = 0;
            *(int *)(a1 + 12) = 0;
        }
        sub_4021a4(a3, a1 + 8);
        *(int *)(a1 + 12) = GlobalLock(*(int *)(a1 + 8));
        path_set_ext(a3, "c16");
        sub_40fa8a(a3);
    }
}
