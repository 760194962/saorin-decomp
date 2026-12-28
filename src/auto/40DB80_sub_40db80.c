#include <windows.h>

// SYMBOL 0x42863D sub_42863d
// SYMBOL 0x43CD40 g_43cd40
// SYMBOL 0x43CD58 g_43cd58
// SYMBOL 0x43CD70 g_43cd70
// SYMBOL 0x43CD88 g_43cd88
// SYMBOL 0x43CDA0 g_43cda0
// SYMBOL 0x45CEF0 g_45cef0
// SYMBOL 0x45CEF4 g_45cef4
// SYMBOL 0x45CEF8 g_45cef8

int sub_42863d();
extern int g_43cd40[];
extern int g_43cd58[];
extern int g_43cd70[];
extern int g_43cd88[];
extern int g_43cda0[];
extern int g_45cef0[];
extern int g_45cef4[];
extern int g_45cef8[];

// FUNCTION 0x40DB80
int sub_40db80(void)
{
    int p;
    int a;

    for (p = 0; p < 6; p++) {
        a = g_43cd40[p];
        sub_42863d(g_43cd58[p], g_43cd70[p], a);
        g_45cef4[a * 7] = g_43cd88[p];
        g_45cef8[a * 7] = g_43cda0[p];
        g_45cef0[a * 7] = 1;
    }
}
