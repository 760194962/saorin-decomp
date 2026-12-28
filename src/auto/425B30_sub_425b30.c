#include <windows.h>



// FUNCTION 0x425B30
int sub_425b30(unsigned char a1)
{
    if (GetAsyncKeyState(a1)) {
        return 1;
    }
    return 0;
}
