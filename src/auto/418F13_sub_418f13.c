#include <windows.h>

// SYMBOL 0x426448 sub_426448

int sub_426448();

// FUNCTION 0x418F13
int sub_418f13(int a1)
{
    int p;
    unsigned char a;
    unsigned char b;

    if (*(int *)a1 == 1) {
        return;
    }
    sub_426448((int)&a, (int)&p, (int)&b);
    if (b & 16 || a & 16) {
        *(int *)a1 = 1;
    }
    if (b & 32 || a & 32) {
        *(int *)a1 = 1;
    }
}
