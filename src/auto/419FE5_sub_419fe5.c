#include <windows.h>

// SYMBOL 0x41797E sub_41797e
// SYMBOL 0x43D820 g_43d820
// SYMBOL 0x43D848 g_43d848
// SYMBOL 0x45ACE0 g_45ace0
// SYMBOL 0x45AD18 g_45ad18
// SYMBOL 0x45AD50 g_45ad50
// SYMBOL 0x45AD88 g_45ad88
// SYMBOL 0x45ADC0 g_45adc0
// SYMBOL 0x45AE10 g_45ae10
// SYMBOL 0x45AE14 g_bets

int sub_41797e();
extern int g_43d820[];
extern int g_43d848[];
extern int g_45ace0;
extern int g_45ad88;
extern int g_45ad50;
extern int g_45ad18;
extern int g_45adc0;
extern int g_45ae10[];
extern int g_bets[];

// FUNCTION 0x419FE5
int sub_419fe5(void)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int g;
    int h;
    int i[1];
    int j;
    int k[10];
    int l;
    int m;

    i[0] = g_45ad18 + g_45ace0;
    h = g_45ad50 + g_45ace0;
    g = g_45ad88 + g_45ace0;
    f = g_45adc0 + g_45ace0;
    e = g_45ad18 + g_45ad50;
    d = g_45ad18 + g_45ad88;
    c = g_45adc0 + g_45ad18;
    b = g_45ad50 + g_45ad88;
    a = g_45adc0 + g_45ad50;
    p = g_45adc0 + g_45ad88;
    for (l = 0; l < 10; l++) {
        k[l] = l;
    }
    for (l = 0; l < 9; l++) {
        for (m = l + 1; m < 10; m++) {
            if ((unsigned)i[m] > i[l]) {
                j = i[l];
                i[l] = i[m];
                i[m] = j;
                j = k[l];
                k[l] = k[m];
                k[m] = j;
            }
        }
    }
    for (l = 0; l < 10; l++) {
        g_45ae10[k[l] * 2] = g_43d820[l] + (unsigned)sub_41797e(2) % g_43d848[l];
        g_bets[l * 2] = 0;
    }
}
