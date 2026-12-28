#include <windows.h>



// FUNCTION 0x417DDF
int sub_417ddf(int a1, int a2, int a3)
{
    __asm {
            pushf
            cld
            mov esi, dword ptr a2
            mov edi, dword ptr a1
            mov ecx, dword ptr a3
            mov ebx, ecx
            shr ecx, 2
            and ebx, 3
            cmp ecx, 0
            je A_417e05
        A_417e02:
            movsd
            loop A_417e02
        A_417e05:
            cmp ebx, 0
            je A_417e13
            mov ecx, ebx
        A_417e10:
            movsb
            loop A_417e10
        A_417e13:
            popf
    }
}
