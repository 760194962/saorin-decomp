#include <windows.h>

// SYMBOL 0x43F100 g_43f100

extern int g_43f100;

// FUNCTION 0x41FDFF
int sub_41fdff(int a1)
{
    int p;
    int a;

    a = 0;
    while (1) {
        p = *(unsigned char *)a1;
        a1++;
        if (!p) {
            break;
        }
        if (p < 128) {
            a++;
        } else if (p >= 160 && p <= 223) {
            if (!g_43f100) {
                a++;
            } else {
                a += 2;
            }
        } else {
            a += 2;
            a1++;
        }
    }
    return a;
}
