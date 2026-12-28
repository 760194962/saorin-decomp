#include <windows.h>

// SYMBOL 0x451238 g_451238
// SYMBOL 0x45123C g_45123c
// SYMBOL 0x451240 g_451240
// SYMBOL 0x451248 g_451248
// SYMBOL 0x451268 g_451268
// SYMBOL 0x451288 g_451288
// SYMBOL 0x45A244 g_45a244
// SYMBOL 0x45A2BC g_45a2bc

extern char g_451238;
extern char g_45123c;
extern char g_451240;
extern int g_451248[];
extern int g_451268[];
extern int g_451288[];
extern int g_45a244;
extern int g_45a2bc;

// FUNCTION 0x4265B4
int sub_4265b4(int a1)
{
    int p;

    WaitForSingleObject(g_45a2bc, -1);
    g_451238 = 0;
    g_45123c = 0;
    g_451240 = 0;
    for (p = 0; p < 8; p++) {
        g_451248[p] = 0;
        g_451268[p] = 0;
        g_451288[p] = 0;
    }
    g_45a244 = a1;
    ReleaseSemaphore(g_45a2bc, 1, 0);
}
