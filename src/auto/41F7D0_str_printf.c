#include <windows.h>

// SYMBOL 0x41FA0B sub_41fa0b
// SYMBOL 0x43F100 g_43f100
// SYMBOL 0x43F108 g_43f108
// SYMBOL 0x43F190 g_43f190
// SYMBOL 0x456534 g_456534
// SYMBOL 0x456538 g_456538
// SYMBOL 0x45653C g_45653c

int sub_41fa0b();
extern int pad0, pad1, pad2, pad3, pad4, pad5, pad6, pad7;     // moves the symbols that follow in the compiler's memory
extern int g_43f100;
extern short g_43f108[];
extern short g_43f190[];
extern int g_456534;
extern int g_456538;
extern int g_45653c;

// FUNCTION 0x41F7D0
int str_printf(int a1, int a2, int a3)
{
    int p;

    g_43f100 = 0;
    g_456534 = (int)&a3;
    g_45653c = 0;
    g_456538 = g_45653c;
    while (1) {
        p = *(unsigned char *)(g_45653c + a2);
        g_45653c++;
        if (!p) {
            break;
        }
        if (p == 94) {
            p = *(unsigned char *)(g_45653c + a2);
            g_45653c++;
            *(char *)(g_456538 + a1) = *(char *)&p;
            g_456538++;
        } else if (p == 37) {
            sub_41fa0b(a1, a2);
        } else if (p == 38) {
            g_43f100 = 0;
        } else if (p == 64) {
            g_43f100 = 1;
        } else if (p == 35) {
            g_43f100 = 2;
        } else if (p < 128) {
            *(char *)(g_456538 + a1) = *(char *)&p;
            g_456538++;
        } else if (p >= 160 && p <= 223) {
            switch (g_43f100) {
            case 0:
                *(char *)(g_456538 + a1) = *(char *)&p;
                g_456538++;
                break;
            case 1:
                p = (p - 160) * 2;
                *(short *)(g_456538 + a1) = *(short *)((char *)g_43f190 + p);
                g_456538 += 2;
                break;
            case 2:
                p = (p - 160) * 2;
                *(short *)(g_456538 + a1) = *(short *)((char *)g_43f108 + p);
                g_456538 += 2;
                break;
            }
        } else {
            *(char *)(g_456538 + a1) = *(char *)&p;
            g_456538++;
            *(char *)(g_456538 + a1) = *(char *)(g_45653c + a2);
            g_45653c++;
            g_456538++;
        }
    }
    *(char *)(g_456538 + a1) = 0;
}
