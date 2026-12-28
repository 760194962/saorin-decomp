#include <windows.h>



// FUNCTION 0x417DA5
int sub_417da5(int a1, int a2)
{
    __asm {
            pushf
            cld
            mov edi, dword ptr a1
            mov ecx, dword ptr a2
            mov ebx, ecx
            shr ecx, 2
            and ebx, 3
            xor eax, eax
            cmp ecx, 0
            je A_417dca
        A_417dc7:
            stosd
            loop A_417dc7
        A_417dca:
            cmp ebx, 0
            je A_417dd8
            mov ecx, ebx
        A_417dd5:
            stosb
            loop A_417dd5
        A_417dd8:
            popf
    }
}
