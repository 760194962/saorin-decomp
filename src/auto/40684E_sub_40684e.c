// ＦＡ ぽぽる
// ＦＡ ぽぽる
#include <windows.h>

// SYMBOL 0x4201AC str_copy
// SYMBOL 0x43C5E0 g_font_changed
// SYMBOL 0x4563B0 g_4563b0
// SYMBOL 0x4563B4 g_4563b4

int str_copy();
extern int g_font_changed;
extern int g_4563b0;
extern int g_4563b4;

// FUNCTION 0x40684E
int __stdcall sub_40684e(int a1, int a2, int a3, int a4)
{
    int p;
    int a;
    int b;

    switch (a2) {
    case 272:
        p = g_4563b0;
        for (a = 0; a < g_4563b4; a++) {
            SendDlgItemMessageA(a1, 1000, 384, 0, p);
            p += 32;
        }
        break;
    case 273:
        switch (a3 & 65535) {
        case 2:
            EndDialog(a1, 0);
            break;
        case 1:
            b = SendDlgItemMessageA(a1, 1000, 392, 0, 0);
            p = g_4563b0;
            p += b * 32;
            str_copy("\x82" "e\x82` \x82\xdb\x82\xdb\x82\xe9", p);
            g_font_changed = 1;
            EndDialog(a1, 1);
            break;
        case 1000:
            if ((unsigned short)((unsigned)a3 >> 16 & 65535) == 2) {
                b = SendDlgItemMessageA(a1, 1000, 392, 0, 0);
                p = g_4563b0;
                p += b * 32;
                str_copy("\x82" "e\x82` \x82\xdb\x82\xdb\x82\xe9", p);
                g_font_changed = 1;
                EndDialog(a1, 1);
            }
            break;
        }
        break;
    case 16:
        EndDialog(a1, 0);
        return 1;
    }
    return 0;
}
