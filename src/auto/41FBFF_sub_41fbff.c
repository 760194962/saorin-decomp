#include <windows.h>

// SYMBOL 0x41FDFF sub_41fdff
// SYMBOL 0x43F100 g_43f100
// SYMBOL 0x43F108 g_43f108
// SYMBOL 0x43F190 g_43f190
// SYMBOL 0x456538 g_456538

int sub_41fdff();
extern int pad0, pad1, pad2, pad3, pad4, pad5, pad6, pad7, pad8, pad9;     // moves the symbols that follow in the compiler's memory
extern int g_43f100;
extern short g_43f108[];
extern short g_43f190[];
extern int g_456538;

// FUNCTION 0x41FBFF
int sub_41fbff(int a1, int a2, int a3, int a4)
{
    int c;
    int p;
    int a;
    int b;

    p = g_456538;
    b = sub_41fdff(a2);
    if (!(a4 & 2)) {
        for (c = b; c < a3; c++) {
            *(char *)(g_456538 + a1) = 32;
            g_456538++;
        }
    }
    while (1) {
        a = *(unsigned char *)a2;
        a2++;
        if (!a) {
            break;
        }
        if (a < 128) {
            *(char *)(g_456538 + a1) = *(char *)&a;
            g_456538++;
        } else if (a >= 160 && a <= 223) {
            switch (g_43f100) {
            case 0:
                *(char *)(g_456538 + a1) = *(char *)&a;
                g_456538++;
                break;
            case 1:
                a = (a - 160) * 2;
                *(short *)(g_456538 + a1) = *(short *)((char *)g_43f190 + a);
                g_456538 += 2;
                break;
            case 2:
                a = (a - 160) * 2;
                *(short *)(g_456538 + a1) = *(short *)((char *)g_43f108 + a);
                g_456538 += 2;
                break;
            }
        } else {
            *(char *)(g_456538 + a1) = *(char *)&a;
            g_456538++;
            *(char *)(g_456538 + a1) = *(char *)a2;
            a2++;
            g_456538++;
        }
        if (a3 > 0 && g_456538 - p >= a3) {
            break;
        }
    }
    if (a4 & 2) {
        for (c = b; c < a3; c++) {
            *(char *)(g_456538 + a1) = 32;
            g_456538++;
        }
    }
}
