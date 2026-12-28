#include <windows.h>



// FUNCTION 0x417EA3
int sub_417ea3(int a1, int a2)
{
    char p[20];
    int a;
    int b;

    a = 0;
    while (1) {
        p[a] = (unsigned)a1 % 10 + 48;
        a++;
        a1 = (unsigned)a1 / 10;
        if (!a1) {
            break;
        }
    }
    for (b = a; b > 0; b--) {
        *(char *)a2 = *((char *)&a + b + 3);
        a2++;
    }
    *(char *)a2 = 0;
}
