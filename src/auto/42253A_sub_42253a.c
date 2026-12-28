// %!2dまい
// %!2dまい
// %!3dポイント
// %!3dポイント
#include <windows.h>

// SYMBOL 0x41F7D0 str_printf
// SYMBOL 0x427E98 sub_427e98
// SYMBOL 0x42890E sub_42890e
// SYMBOL 0x4506C8 g_4506c8
// SYMBOL 0x45A774 g_45a774
// SYMBOL 0x45ADC8 g_45adc8
// SYMBOL 0x45B278 g_45b278

int str_printf();
int sub_427e98();
int sub_42890e();
extern int g_4506c8[];
extern int g_45a774;
extern int g_45adc8[];
extern int g_45b278[];

// FUNCTION 0x42253A
int sub_42253a(void)
{
    int p[4];
    int a;

    sub_42890e(0);
    if (!g_45a774) {
        for (a = 0; a < 2; a++) {
            str_printf((int)p, "%!2d\x82\xdc\x82\xa2", g_45b278[a]);
            sub_427e98((int)p, 0, g_4506c8[a], 71, 73, 24, 0);
        }
        return;
    }
    for (a = 0; a < 2; a++) {
        str_printf((int)p, "%!3d\x83|\x83" "C\x83\x93\x83g", g_45adc8[a]);
        sub_427e98((int)p, 0, g_4506c8[a], 71, 73, 24, 0);
    }
}
