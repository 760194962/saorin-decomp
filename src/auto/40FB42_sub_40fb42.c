#include <windows.h>

// SYMBOL 0x40F9BD sub_40f9bd
// SYMBOL 0x423610 sub_423610

int sub_40f9bd();
int sub_423610();

// FUNCTION 0x40FB42
int sub_40fb42(int a1, int a2)
{
    char p;
    int a;
    int b;
    int d;
    int e;
    int c;

    if (sub_423610(a1, a2, 1, (int)&a)) {
        b = GlobalLock(a);
        c = *(unsigned short *)b;
        b += 2;
        for (e = 0; c > e; e++) {
            d = *(unsigned char *)b;
            b++;
            p = *(char *)b;
            b++;
            *((char *)&p + 1) = *(char *)b;
            b++;
            *((char *)&p + 2) = *(char *)b;
            b++;
            *((char *)&p + 3) = 1;
            sub_40f9bd(d, (int)&p);
        }
        GlobalUnlock(a);
        GlobalFree(a);
    }
}
