#include <windows.h>

// SYMBOL 0x43F218 g_43f218
// SYMBOL 0x43F230 g_43f230
// SYMBOL 0x43F250 g_43f250
// SYMBOL 0x456528 g_456528
// SYMBOL 0x456538 g_456538

extern int pad0, pad1, pad2, pad3, pad4, pad5, pad6, pad7, pad8, pad9;     // moves the symbols that follow in the compiler's memory
extern unsigned char g_43f218[];
extern short g_43f230[];
extern short g_43f250;
extern char g_456528[];
extern int g_456538;

// FUNCTION 0x41FE91
int sub_41fe91(int a1, int a2, int a3, int a4)
{
    int p;
    int a;

    if (a3 != -1 && a3 < a2) {
        if (a4 & 1) {
            for (a = 0; a < a3; a++) {
                *(short *)(g_456538 + a1) = g_43f250;
                g_456538 += 2;
            }
        } else {
            for (a = 0; a < a3; a++) {
                *(char *)(g_456538 + a1) = 45;
                g_456538++;
            }
        }
        return;
    }
    if (!(a4 & 2)) {
        if (a4 & 8) {
            p = 0;
        } else {
            p = 17;
        }
        if (a4 & 1) {
            for (a = a2; a < a3; a++) {
                *(short *)(g_456538 + a1) = g_43f230[p];
                g_456538 += 2;
            }
        } else {
            p = g_43f218[p];
            for (a = a2; a < a3; a++) {
                *(char *)(g_456538 + a1) = *(char *)&p;
                g_456538++;
            }
        }
    }
    for (a = a2 - 1; a >= 0; a--) {
        p = g_456528[a];
        if (a4 & 1) {
            *(short *)(g_456538 + a1) = g_43f230[p];
            g_456538 += 2;
        } else {
            *(char *)(g_456538 + a1) = g_43f218[p];
            g_456538++;
        }
    }
    if (a4 & 2) {
        for (a = a2; a < a3; a++) {
            *(char *)(g_456538 + a1) = 32;
            g_456538++;
        }
        if (a4 & 1) {
            for (a = a2; a < a3; a++) {
                *(char *)(g_456538 + a1) = 32;
                g_456538++;
            }
        }
    }
}
