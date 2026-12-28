#include <windows.h>

// SYMBOL 0x40586A sub_40586a
// SYMBOL 0x4059B6 cd_stop
// SYMBOL 0x40DD10 sub_40dd10
// SYMBOL 0x40DDE8 sub_40dde8
// SYMBOL 0x40DEC0 sub_40dec0
// SYMBOL 0x41797E sub_41797e
// SYMBOL 0x41E7E0 sub_41e7e0
// SYMBOL 0x41EA10 sub_41ea10
// SYMBOL 0x41EB08 sub_41eb08
// SYMBOL 0x41EBED sub_41ebed
// SYMBOL 0x41EC49 sub_41ec49
// SYMBOL 0x41ED43 sub_41ed43
// SYMBOL 0x41EDF6 sub_41edf6
// SYMBOL 0x41EECB sub_41eecb
// SYMBOL 0x459EBC g_459ebc
// SYMBOL 0x45A21C g_45a21c
// SYMBOL 0x45A76C g_45a76c
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45ACC4 g_45acc4

int sub_40586a();
int cd_stop();
int sub_40dd10();
int sub_40dde8();
int sub_40dec0();
int sub_41797e();
int sub_41e7e0();
int sub_41ea10();
int sub_41eb08();
int sub_41ebed();
int sub_41ec49();
int sub_41ed43();
int sub_41edf6();
int sub_41eecb();
extern int g_459ebc;
extern int g_45a21c;
extern int g_45a76c;
extern int g_45ab74;
extern int g_45acc4[];

// FUNCTION 0x41E890
int sub_41e890(void)
{
    int p;

    sub_40586a(g_459ebc, 22);
    g_45a21c = 0;
    while (1) {
        sub_41797e(1);
        if (g_45ab74 == 9) {
            break;
        }
        if (g_45a76c == 1) {
            g_45a76c = 0;
            sub_40dec0();
            sub_40dde8();
            sub_40dd10();
        }
        for (p = 0; p < 5; p++) {
            switch (g_45acc4[p * 14]) {
            case 1:
                break;
            case 0:
                sub_41ea10(p);
                break;
            case 4:
                sub_41eb08(p);
                break;
            case 2:
                sub_41ebed(p);
                break;
            case 3:
                sub_41ec49(p);
                break;
            case 5:
                sub_41ed43(p);
                break;
            case 6:
                sub_41edf6(p);
                break;
            case 7:
                sub_41eecb(p);
                break;
            }
        }
        sub_41e7e0();
        if ((unsigned)g_45a21c >= 2) {
            break;
        }
    }
    cd_stop(g_459ebc);
}
