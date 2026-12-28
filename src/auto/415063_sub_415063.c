#include <windows.h>



// FUNCTION 0x415063
int sub_415063(int a1, int a2, unsigned char a3)
{
    __asm {
            mov esi, dword ptr a1
            mov edi, dword ptr a2
            xor eax, eax
            mov al, byte ptr a3
            mov ebx, 0xc
            mov ecx, 0xa
        A_41507e:
            mov edx, ecx
            mov ecx, 4
        A_415085:
            cmp byte ptr [esi], ah
            je A_41508f
            mov byte ptr [edi], al
        A_41508f:
            inc esi
            inc edi
            loop A_415085
            add edi, ebx
            mov ecx, edx
            loop A_41507e
    }
}
