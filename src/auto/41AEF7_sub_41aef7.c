// さおりんと一緒
// さおりんと一緒を終了しますか？
#include <windows.h>

// SYMBOL 0x405902 sub_405902
// SYMBOL 0x40E960 sub_40e960
// SYMBOL 0x40E9E0 sub_40e9e0
// SYMBOL 0x40F8EF sub_40f8ef
// SYMBOL 0x41F550 sub_41f550
// SYMBOL 0x41F69F sub_41f69f
// SYMBOL 0x425B63 sub_425b63
// SYMBOL 0x459EBC g_459ebc
// SYMBOL 0x45A254 g_45a254
// SYMBOL 0x45A258 g_45a258
// SYMBOL 0x45A2A4 g_45a2a4
// SYMBOL 0x45A2A8 g_45a2a8
// SYMBOL 0x45A6DC g_45a6dc
// SYMBOL 0x45A710 g_text_dc
// SYMBOL 0x45A728 g_45a728
// SYMBOL 0x45A75C g_45a75c
// SYMBOL 0x45A760 g_45a760
// SYMBOL 0x45A76C g_45a76c
// SYMBOL 0x45A88C g_45a88c
// SYMBOL 0x45A890 g_45a890
// SYMBOL 0x45AAD4 g_45aad4
// SYMBOL 0x45AADC g_45aadc
// SYMBOL 0x45AB74 g_45ab74
// SYMBOL 0x45AB7C g_45ab7c
// SYMBOL 0x45AC8C g_45ac8c
// SYMBOL 0x45AC94 g_45ac94

int sub_405902();
int sub_40e960();
int sub_40e9e0();
int sub_40f8ef();
int sub_41f550();
int sub_41f69f();
int sub_425b63();
extern int g_459ebc;
extern int g_45a254;
extern int g_45a258;
extern int g_45a2a4;
extern int g_45a2a8;
extern int g_45a6dc;
extern int g_text_dc;
extern int g_45a728;
extern int g_45a75c;
extern int g_45a760;
extern int g_45a76c;
extern int g_45a88c;
extern int g_45a890;
extern int g_45aad4;
extern int g_45aadc;
extern int g_45ab74;
extern int g_45ab7c;
extern int g_45ac8c;
extern int g_45ac94;

// FUNCTION 0x41AEF7
int __stdcall sub_41aef7(int a1, unsigned a2, int a3, int a4)
{
    int p[16];
    int a;

    switch (a2) {
    case 1:
        sub_41f550(a1, a3, a4);
        break;
    case 2:
        sub_41f69f(a3, a4);
        break;
    case 16:
        if (g_45ab74 == 11) {
            g_45ab74 = 9;
        } else if (MessageBoxA(g_459ebc, "\x82\xb3\x82\xa8\x82\xe8\x82\xf1\x82\xc6\x88\xea\x8f\x8f\x82\xf0\x8fI\x97\xb9\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81H", "\x82\xb3\x82\xa8\x82\xe8\x82\xf1\x82\xc6\x88\xea\x8f\x8f", 1) == 1) {
            g_45ab74 = 9;
        }
        break;
    case 273:
        sub_40e9e0(a3, a4);
        break;
    case 258:
        sub_40e960(a3, a4);
        break;
    case 15:
        a = BeginPaint(g_459ebc, (int)p);
        EndPaint(g_459ebc, (int)p);
        g_45a76c = 1;
        break;
    case 5:
        if (a4 & 65535) {
            g_45a75c = a4 & 65535;
        }
        if ((unsigned short)((unsigned)a4 >> 16 & 65535)) {
            g_45a760 = (unsigned short)((unsigned)a4 >> 16 & 65535);
        }
        g_45a76c = 1;
        break;
    case 957:
        g_45a728 = 0;
        break;
    case 6:
        break;
    case 275:
        sub_405902(g_459ebc);
        break;
    case 512:
        g_45a890 = a4 & 65535;
        g_45a88c = (unsigned short)((unsigned)a4 >> 16 & 65535);
        if (a3 & 1) {
            g_45a6dc = 1;
        } else {
            g_45a6dc = 0;
        }
        if (a3 & 2) {
            g_45ab7c = 1;
        } else {
            g_45ab7c = 0;
        }
        if (a3 & 3) {
            sub_425b63();
        }
        break;
    case 517:
        g_45ab7c = 0;
        g_45ac94 = a4 & 65535;
        g_45ac8c = (unsigned short)((unsigned)a4 >> 16 & 65535);
        g_45a890 = a4 & 65535;
        g_45a88c = (unsigned short)((unsigned)a4 >> 16 & 65535);
        sub_425b63();
        break;
    case 514:
        g_45a6dc = 0;
        g_45a258 = a4 & 65535;
        g_45a254 = (unsigned short)((unsigned)a4 >> 16 & 65535);
        g_45a890 = a4 & 65535;
        g_45a88c = (unsigned short)((unsigned)a4 >> 16 & 65535);
        sub_425b63();
        break;
    case 516:
        g_45ab7c = 1;
        g_45a2a8 = a4 & 65535;
        g_45a2a4 = (unsigned short)((unsigned)a4 >> 16 & 65535);
        g_45a890 = a4 & 65535;
        g_45a88c = (unsigned short)((unsigned)a4 >> 16 & 65535);
        sub_425b63();
        break;
    case 513:
        g_45a6dc = 1;
        g_45aadc = a4 & 65535;
        g_45aad4 = (unsigned short)((unsigned)a4 >> 16 & 65535);
        g_45a890 = a4 & 65535;
        g_45a88c = (unsigned short)((unsigned)a4 >> 16 & 65535);
        sub_425b63();
        break;
    case 256:
    case 257:
        sub_425b63();
        break;
    case 783:
    case 785:
        sub_40f8ef(g_text_dc);
        break;
    default:
        return DefWindowProcA(a1, a2, a3, a4);
    }
    return 0;
}
