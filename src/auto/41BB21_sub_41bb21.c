#include <windows.h>

// SYMBOL 0x402294 file_load

int file_load();

// FUNCTION 0x41BB21
int sub_41bb21(void)
{
    int p;
    int a;

    if (file_load("saorin.ini", (int)&a)) {
        p = GlobalLock(a);
        GlobalUnlock(a);
        GlobalFree(a);
    }
}
