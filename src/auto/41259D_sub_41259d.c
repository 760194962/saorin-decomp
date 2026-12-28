#include <windows.h>



// FUNCTION 0x41259D
int sub_41259d(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12)
{
    int p;

    if (a4 < 0 || (a6 <= a4 || (a5 < 0 || (a7 <= a5 || (a9 < 0 || (a11 <= a9 || (a10 < 0 || a12 <= a10))))))) {
        return;
    }
    if (!a3 || !a8) {
        return;
    }
    p = a6 - a4;
    if (p < a1) {
        a1 = p;
    }
    p = a7 - a5;
    if (p < a2) {
        a2 = p;
    }
    p = a11 - a9;
    if (p < a1) {
        a1 = p;
    }
    p = a12 - a10;
    if (p < a2) {
        a2 = p;
    }
    if (a1 <= 0 || a2 <= 0) {
        return;
    }
    a3 += (a6 * a5 + a4) * 2;
    a8 += (a11 * a10 + a9) * 2;
    __asm {
            mov esi, dword ptr a3
            mov edi, dword ptr a8
            mov ebx, dword ptr a6
            mov edx, dword ptr a11
            shl ebx, 1
            shl edx, 1
            mov ecx, dword ptr a2
        A_4126d4:
            push esi
            push edi
            push ecx
            mov ecx, dword ptr a1
        A_4126da:
            mov ax, word ptr [esi]
            mov word ptr [edi], ax
            add esi, 2
            add edi, 2
            loop A_4126da
            pop ecx
            pop edi
            add edi, edx
            pop esi
            add esi, ebx
            loop A_4126d4
    }
}
