#include <windows.h>

// SYMBOL 0x459EBC g_459ebc

extern int g_459ebc;

// FUNCTION 0x417C1A
int sub_417c1a(void)
{
    int p[7];

    while (PeekMessageA((int)p, g_459ebc, 0, 0, 1)) {
    }
    while (!GetInputState()) {
    }
    while (PeekMessageA((int)p, g_459ebc, 0, 0, 1)) {
    }
    while (!GetInputState()) {
    }
}
