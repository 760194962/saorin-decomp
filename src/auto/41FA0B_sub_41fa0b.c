#include <windows.h>

// SYMBOL 0x41FBFF sub_41fbff
// SYMBOL 0x41FE91 sub_41fe91
// SYMBOL 0x456528 g_456528
// SYMBOL 0x456534 g_456534
// SYMBOL 0x456538 g_456538
// SYMBOL 0x45653C g_45653c

int sub_41fbff();
int sub_41fe91();
extern int pad0, pad1, pad2, pad3, pad4, pad5, pad6, pad7, pad8;     // moves the symbols that follow in the compiler's memory
extern char g_456528[];
extern int g_456534;
extern int g_456538;
extern int g_45653c;

// FUNCTION 0x41FA0B
int sub_41fa0b(int a1, int a2)
{
    int p;
    int b;
    int c;
    int d;
    int e;
    int a;
    int f;

    p = 0;
    d = -1;
    while (1) {
        b = *(unsigned char *)(g_45653c + a2);
        g_45653c++;
        if (b > 96) {
            b -= 32;
        }
        if (b == 67) {
            *(char *)(g_456538 + a1) = *(char *)g_456534;
            g_456538++;
            g_456534 += 4;
            return;
        } else if (b == 83) {
            sub_41fbff(a1, *(int *)g_456534, d, p);
            g_456534 += 4;
            return;
        } else if (b == 33) {
            p |= 1;
        } else if (b == 45) {
            p |= 2;
        } else if (b >= 48 && b <= 57) {
            if (b == 48) {
                p |= 8;
            }
            d = b - 48;
            while (1) {
                b = *(unsigned char *)(g_45653c + a2);
                g_45653c++;
                if (b < 48 || b > 57) {
                    break;
                }
                d = d * 5 * 2 + b - 48;
            }
            g_45653c--;
        } else if (b == 68 || b == 88) {
            if (b == 68) {
                a = 10;
            } else {
                a = 16;
            }
            f = *(int *)g_456534;
            c = 0;
            while (1) {
                e = (unsigned)f / a;
                g_456528[c] = f - a * e;
                c++;
                if (!e) {
                    break;
                }
                f = e;
            }
            sub_41fe91(a1, c, d, p);
            g_456534 += 4;
            return;
        }
    }
}
