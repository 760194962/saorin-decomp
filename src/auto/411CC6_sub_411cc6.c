#include <windows.h>

// SYMBOL 0x401F50 path_set_ext
// SYMBOL 0x401FB4 sub_401fb4
// SYMBOL 0x4021A4 sub_4021a4
// SYMBOL 0x40FA8A sub_40fa8a

int path_set_ext();
int sub_401fb4();
int sub_4021a4();
int sub_40fa8a();

// FUNCTION 0x411CC6
int sub_411cc6(int a1, int a2, int a3, int a4, int a5, int a6)
{
    int a;
    int p;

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
    if (a4 && sub_401fb4(a4, 0, 0)) {
        if (*(int *)(a1 + 24)) {
            GlobalUnlock(*(int *)(a1 + 24));
            GlobalFree(*(int *)(a1 + 24));
            *(int *)(a1 + 24) = 0;
            *(int *)(a1 + 28) = 0;
        }
        sub_4021a4(a4, a1 + 24);
        *(int *)(a1 + 28) = GlobalLock(*(int *)(a1 + 24));
    }
    if (a6 && sub_401fb4(a6, 0, 0)) {
        if (*(int *)(a1 + 48)) {
            GlobalUnlock(*(int *)(a1 + 48));
            GlobalFree(*(int *)(a1 + 48));
            *(int *)(a1 + 48) = 0;
            *(int *)(a1 + 52) = 0;
        }
        sub_4021a4(a6, a1 + 48);
        *(int *)(a1 + 52) = GlobalLock(*(int *)(a1 + 48));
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
        if (*(int *)(a1 + 16)) {
            GlobalUnlock(*(int *)(a1 + 16));
            GlobalFree(*(int *)(a1 + 16));
            *(int *)(a1 + 16) = 0;
            *(int *)(a1 + 20) = 0;
        }
        a = *(unsigned short *)*(int *)(a1 + 12);
        *(int *)(a1 + 16) = GlobalAlloc(8258, a * 2);
        *(int *)(a1 + 20) = GlobalLock(*(int *)(a1 + 16));
        for (p = 0; p < a; p++) {
            *(short *)(*(int *)(a1 + 20) + p * 2) = p;
        }
    }
    if (a5 && sub_401fb4(a5, 0, 0)) {
        if (*(int *)(a1 + 32)) {
            GlobalUnlock(*(int *)(a1 + 32));
            GlobalFree(*(int *)(a1 + 32));
            *(int *)(a1 + 32) = 0;
            *(int *)(a1 + 36) = 0;
        }
        sub_4021a4(a5, a1 + 32);
        *(int *)(a1 + 36) = GlobalLock(*(int *)(a1 + 32));
        path_set_ext(a5, "c16");
        sub_40fa8a(a5);
        if (*(int *)(a1 + 40)) {
            GlobalUnlock(*(int *)(a1 + 40));
            GlobalFree(*(int *)(a1 + 40));
            *(int *)(a1 + 40) = 0;
            *(int *)(a1 + 44) = 0;
        }
        a = *(unsigned short *)*(int *)(a1 + 36);
        a++;
        *(int *)(a1 + 40) = GlobalAlloc(8258, a * 2);
        *(int *)(a1 + 44) = GlobalLock(*(int *)(a1 + 40));
        for (p = 0; p < a; p++) {
            *(short *)(*(int *)(a1 + 44) + p * 2) = p;
        }
    }
}
