#include <windows.h>

// SYMBOL 0x4070F9 sub_4070f9
// SYMBOL 0x40A770 sub_40a770
// SYMBOL 0x40CF96 sub_40cf96
// SYMBOL 0x420C96 sub_420c96
// SYMBOL 0x45A20C g_45a20c
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45ABBC g_45abbc

int sub_4070f9();
int sub_40a770();
int sub_40cf96();
int sub_420c96();
extern int g_45a20c;
extern int g_45ab74;
extern int g_45abbc;

// FUNCTION 0x40CA69
int sub_40ca69(int a1)
{
    int p;
    int a;

    g_45ab74 = 11;
    switch (a1) {
    case 0:
        p = 0;
        break;
    case 1:
        p = 5;
        break;
    case 2:
        p = 10;
        break;
    case 3:
        p = 15;
        break;
    }
    g_45abbc = 0;
    g_45a20c = 1;
    sub_40cf96(p);
    sub_40a770();
    switch (a1) {
    case 0:
        for (a = 70; a <= 81; a++) {
            sub_420c96(a);
        }
        break;
    case 1:
        for (a = 90; a <= 98; a++) {
            sub_420c96(a);
        }
        break;
    case 2:
        for (a = 100; a <= 109; a++) {
            sub_420c96(a);
        }
        break;
    case 3:
        for (a = 110; a <= 117; a++) {
            sub_420c96(a);
        }
        break;
    }
    sub_4070f9(0);
    g_45a20c = 0;
    g_45abbc = 1;
    g_45ab74 = 10;
}
