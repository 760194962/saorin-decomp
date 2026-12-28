#include <windows.h>

// SYMBOL 0x4021A4 sub_4021a4
// SYMBOL 0x40F9BD sub_40f9bd

int sub_4021a4();
int sub_40f9bd();

// FUNCTION 0x40FA8A
int sub_40fa8a(int a1)
{
    char p;
    int a;
    int b;
    int c;
    int d;
    int e;

    if (sub_4021a4(a1, (int)&a)) {
        b = GlobalLock(a);
        c = *(unsigned short *)b;
        b += 2;
        for (e = 0; e < c; e++) {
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
