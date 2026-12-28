#include <windows.h>



// FUNCTION 0x408741
int sub_408741(int a1, int a2, int a3, int a4, int a5)
{
    __asm {
            push esi
            push edi
            mov eax, dword ptr a1
            mov ebx, dword ptr a3
            mov ecx, dword ptr a2
            mov edx, dword ptr a4
            mov esi, eax
            add esi, ebx
            rcr esi, 1
            mov edi, ecx
            add edi, edx
            rcr edi, 1
        A_408763:
            cmp esi, dword ptr a5
            je A_4087a2
            ja A_40878a
            mov eax, esi
            add esi, ebx
            rcr esi, 1
            cmp esi, eax
            je A_4087a2
            mov ecx, edi
            add edi, edx
            rcr edi, 1
            jmp short A_408763
        A_40878a:
            mov ebx, esi
            add esi, eax
            rcr esi, 1
            cmp esi, ebx
            je A_4087a2
            mov edx, edi
            add edi, ecx
            rcr edi, 1
            jmp short A_408763
        A_4087a2:
            mov dword ptr a1, edi
            pop edi
            pop esi
    }
    return a1;
}
