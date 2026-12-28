#include <windows.h>

// SYMBOL 0x41BD67 sub_41bd67
// SYMBOL 0x4564F8 g_4564f8
// SYMBOL 0x4564FC g_4564fc
// SYMBOL 0x456500 g_456500
// SYMBOL 0x456504 g_456504
// SYMBOL 0x456508 g_456508

int sub_41bd67();
extern int g_4564fc;
extern int g_456504;
extern int g_4564f8;
extern int g_456508;
extern int g_456500;

// FUNCTION 0x41797E
int sub_41797e(int a1)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;

    if (a1 == 2) {
        if (g_4564fc & 1) {
            g_4564fc >>= 1;
            g_4564fc = g_4564fc * 33;
        } else {
            g_4564fc >>= 2;
            g_4564fc = g_4564fc * 33;
        }
    } else {
        sub_41bd67((int)&b, (int)&p, (int)&a, (int)&d, (int)&g_456504, (int)&g_4564f8, (int)&g_456508, (int)&g_456500);
        if (!a1) {
            g_4564fc = g_456500 + g_456500 % 33 + g_456508 + g_4564f8 + g_456504;
            g_4564fc <<= 8;
            g_4564fc = g_456500 + g_456500 % 33 + g_456508 + g_4564f8 + g_456504;
            g_4564fc <<= 8;
            g_4564fc = g_456500 + g_456500 % 33 + g_456508 + g_4564f8 + g_456504;
            g_4564fc <<= 8;
            g_4564fc = g_456500 + g_456500 % 33 + g_456508 + g_4564f8 + g_456504;
        }
        if (a1 == 1) {
            c = g_456508 + g_4564f8 + g_456504;
            e = g_456508 + g_456500 % 33 + g_4564f8;
            g_4564fc += c;
            g_4564fc ^= c;
            g_4564fc += e;
            c <<= 8;
            e <<= 8;
            g_4564fc += c;
            g_4564fc ^= c;
            g_4564fc += e;
            c <<= 8;
            e <<= 8;
            g_4564fc += c;
            g_4564fc ^= c;
            g_4564fc += e;
            c <<= 8;
            e <<= 8;
            g_4564fc += c;
            g_4564fc ^= c;
            g_4564fc += e;
        }
    }
    if (!g_4564fc) {
        g_4564fc += (g_456508 + g_4564f8 + g_456504 + 6254) * 33;
    }
    return g_4564fc;
}
