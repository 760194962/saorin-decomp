// ＦＡ ぽぽる
// ＦＡ ぽぽる
#include <windows.h>

// SYMBOL 0x406792 sub_406792
// SYMBOL 0x406C4A sub_406c4a
// SYMBOL 0x43C5E0 g_font_changed
// SYMBOL 0x45ABA4 g_45aba4

int sub_406792();
int sub_406c4a();
extern int pad0, pad1, pad2, pad3, pad4, pad5, pad6, pad7, pad8, pad9, pad10;     // moves the symbols that follow in the compiler's memory
extern int g_font_changed;
extern int g_45aba4;

// FUNCTION 0x406BD9
int sub_406bd9(int a1)
{
    if (g_45aba4 != a1 || g_font_changed == 1) {
        if (a1 > 60) {
            a1 = 60;
        }
        g_font_changed = 0;
        while (1) {
            if (!sub_406c4a("\x82" "e\x82` \x82\xdb\x82\xdb\x82\xe9", a1, 0, 400)) {
                return;
            }
            sub_406792();
        }
    }
}
