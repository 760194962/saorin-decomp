#include <windows.h>

// SYMBOL 0x451238 g_451238
// SYMBOL 0x45123C g_45123c
// SYMBOL 0x451240 g_451240
// SYMBOL 0x451268 g_451268
// SYMBOL 0x45126C g_45126c
// SYMBOL 0x451270 g_451270
// SYMBOL 0x451274 g_451274
// SYMBOL 0x451278 g_451278
// SYMBOL 0x45127C g_45127c
// SYMBOL 0x451288 g_451288
// SYMBOL 0x45A2BC g_45a2bc

extern char g_451238;
extern unsigned char g_45123c;
extern char g_451240;
extern int g_451268;
extern int g_45126c;
extern int g_451270;
extern int g_451274;
extern int g_451278;
extern int g_45127c;
extern int g_451288[];
extern int g_45a2bc;

// FUNCTION 0x426448
int sub_426448(int a1, int a2, int a3)
{
    int p;

    WaitForSingleObject(g_45a2bc, -1);
    *(char *)a1 = g_451238;
    *(char *)a2 = *(char *)&g_45123c;
    *(char *)a3 = g_451240;
    if (g_451268) {
        g_45123c = g_45123c & -2;
        g_451268 = 0;
    }
    if (g_45126c) {
        g_45123c = g_45123c & -5;
        g_45126c = 0;
    }
    if (g_451270) {
        g_45123c = g_45123c & -9;
        g_451270 = 0;
    }
    if (g_451274) {
        g_45123c = g_45123c & -3;
        g_451274 = 0;
    }
    if (g_451278) {
        g_45123c = g_45123c & -17;
        g_451278 = 0;
    }
    if (g_45127c) {
        g_45123c = g_45123c & -33;
        g_45127c = 0;
    }
    g_451240 = 0;
    for (p = 0; p < 8; p++) {
        if (g_451288[p] == 1) {
            g_451288[p] = 2;
        }
    }
    ReleaseSemaphore(g_45a2bc, 1, 0);
}
