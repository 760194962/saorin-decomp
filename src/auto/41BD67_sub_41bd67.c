#include <windows.h>



// FUNCTION 0x41BD67
int sub_41bd67(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;

    GetSystemTime((int)&d);
    *(int *)a4 = c & 65535;
    *(int *)a5 = ((b & 65535) + 9) % 24;
    *(int *)a6 = *(unsigned short *)((char *)&b + 2);
    *(int *)a7 = a & 65535;
    *(int *)a8 = *(unsigned short *)((char *)&a + 2);
    if ((b & 65535) < 15) {
        e = *(unsigned short *)((char *)&c + 2);
    } else {
        e = *(unsigned short *)((char *)&c + 2) + 1;
    }
    p = *(unsigned short *)((char *)&d + 2);
    f = d & 65535;
    if (p == 1 || (p == 3 || (p == 5 || (p == 7 || (p == 8 || (p == 10 || p == 12)))))) {
        if (e == 32) {
            e = 1;
            p++;
        }
    } else if (p == 2) {
        if (!(f % 4)) {
            if (e == 30) {
                e = 1;
                p++;
            }
        } else if (e == 29) {
            e = 1;
            p++;
        }
    } else if (e == 31) {
        e = 1;
        p++;
    }
    if (p == 13) {
        p = 1;
    }
    *(int *)a3 = e;
    *(int *)a2 = p;
    *(int *)a1 = f;
}
