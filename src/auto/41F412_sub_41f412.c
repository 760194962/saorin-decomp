#include <windows.h>

// SYMBOL 0x402294 file_load

int file_load();

// FUNCTION 0x41F412
int sub_41f412(void)
{
    int p;
    int a;

    if (file_load("breakdwn.ini", (int)&a)) {
        p = GlobalLock(a);
        GlobalUnlock(a);
        GlobalFree(a);
    }
}
