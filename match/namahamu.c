#include <windows.h>

// SYMBOL 0x402294 file_load
// SYMBOL 0x40236B file_save
// SYMBOL 0x45A2B8 g_money
// SYMBOL 0x45AE14 g_bets

typedef struct { int amount, a; } Bet;

extern int g_money;
extern Bet g_bets[10];

int  file_load(char *name, HGLOBAL *h);
void file_save(char *name, void *p, int size, int n);

// FUNCTION 0x405033
void race_money_load(void)
{
    HGLOBAL h;
    DWORD  *p;

    g_money = 100;
    if (file_load("namahamu.ini", &h)) {
        p = GlobalLock(h);
        if (*p <= 999999)
            g_money = *p;
        GlobalUnlock(h);
        GlobalFree(h);
    }
}

// FUNCTION 0x40509E
void race_money_save(void)
{
    int i;

    for (i = 0; i < 10; i++)
        g_money += g_bets[i].amount;
    file_save("namahamu.ini", &g_money, 4, 1);
}
