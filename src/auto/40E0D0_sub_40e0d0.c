#include <windows.h>

// SYMBOL 0x40586A sub_40586a
// SYMBOL 0x4059B6 cd_stop
// SYMBOL 0x405B8D sub_405b8d
// SYMBOL 0x40DFF0 sub_40dff0
// SYMBOL 0x40E482 sub_40e482
// SYMBOL 0x40E727 sub_40e727
// SYMBOL 0x41797E sub_41797e
// SYMBOL 0x419150 sub_419150
// SYMBOL 0x41961A sub_41961a
// SYMBOL 0x4228EF sub_4228ef
// SYMBOL 0x42A5EE sub_42a5ee
// SYMBOL 0x459EBC g_459ebc
// SYMBOL 0x45A764 g_45a764
// SYMBOL 0x45A768 g_45a768
// SYMBOL 0x45A8A4 g_45a8a4
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45AB88 g_45ab88
// SYMBOL 0x45AB8C g_45ab8c
// SYMBOL 0x45ACA4 g_45aca4
// SYMBOL 0x45ADE8 g_45ade8
// SYMBOL 0x45B28C g_45b28c

int sub_40586a();
int cd_stop();
int sub_405b8d();
int sub_40dff0();
int sub_40e482();
int sub_40e727();
int sub_41797e();
int sub_419150();
int sub_41961a();
int sub_4228ef();
int sub_42a5ee();
extern int g_459ebc;
extern int g_45a764;
extern int g_45a768;
extern int g_45a8a4[];
extern int g_45ab74;
extern int g_45ab88;
extern int g_45ab8c;
extern int g_45aca4;
extern int g_45ade8;
extern int g_45b28c;

// FUNCTION 0x40E0D0
int sub_40e0d0(void)
{
    int p;

    sub_40586a(g_459ebc, 19);
    p = 0;
    sub_42a5ee(1, 0);
    sub_4228ef();
    while (1) {
        sub_41797e(1);
        if (g_45ab74 == 9) {
            break;
        }
        g_45ab88 = 0;
        g_45ab8c = 0;
        while (1) {
            if (g_45b28c == 1) {
                break;
            }
            sub_419150();
            sub_405b8d(g_45ade8, 0);
            if (g_45ab74 == 9) {
                break;
            }
            g_45a764 = g_45aca4;
            g_45a8a4[g_45a764 * 5] = 1;
            sub_40dff0();
            sub_419150();
            sub_405b8d(g_45ade8, 0);
            if (g_45ab74 == 9) {
                break;
            }
            g_45a768 = g_45aca4;
            g_45a8a4[g_45a768 * 5] = 1;
            sub_40dff0();
            Sleep(300);
            if (!sub_40e482(0)) {
                break;
            }
            g_45a8a4[g_45a764 * 5] = 0;
            g_45a8a4[g_45a768 * 5] = 0;
            sub_40dff0();
            if (g_45ab74 == 9) {
                break;
            }
            if (sub_40e727()) {
                p = 1;
                break;
            }
        }
        Sleep(600);
        if (p == 1) {
            break;
        }
        if (g_45ab74 == 9) {
            break;
        }
        g_45a8a4[g_45a764 * 5] = 0;
        g_45a8a4[g_45a768 * 5] = 0;
        sub_40dff0();
        if (g_45ab74 == 9) {
            break;
        }
        while (1) {
            g_45b28c = 0;
            sub_41961a(1);
            sub_405b8d(g_45ade8, 0);
            if (g_45ab74 == 9) {
                break;
            }
            g_45a8a4[g_45a764 * 5] = 1;
            sub_40dff0();
            Sleep(300);
            sub_41961a(2);
            sub_405b8d(g_45ade8, 0);
            if (g_45ab74 == 9) {
                break;
            }
            g_45a8a4[g_45a768 * 5] = 1;
            sub_40dff0();
            Sleep(300);
            if (!sub_40e482(1)) {
                break;
            }
            g_45a8a4[g_45a764 * 5] = 0;
            g_45a8a4[g_45a768 * 5] = 0;
            sub_40dff0();
            if (g_45ab74 == 9) {
                break;
            }
            if (sub_40e727()) {
                p = 1;
                break;
            }
        }
        if (p == 1) {
            Sleep(500);
            break;
        }
        Sleep(200);
        sub_42a5ee(2, 0);
        sub_40dff0();
        sub_42a5ee(1, 0);
        Sleep(400);
        if (g_45ab74 == 9) {
            break;
        }
        g_45a8a4[g_45a764 * 5] = 0;
        g_45a8a4[g_45a768 * 5] = 0;
        sub_40dff0();
    }
    cd_stop(g_459ebc);
    Sleep(1000);
}
