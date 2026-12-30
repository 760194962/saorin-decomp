#include "match.h"

extern WORD g_music_on, g_se_on, g_skip_on, g_auto_cursor;

/* The settings dialog: four check boxes (1003 music, 1002 sound effects, 1004 skip text already read,
 * 1005 move the pointer to menus) */
// FUNCTION 0x40DEE0
BOOL CALLBACK config_dlg(HWND dlg, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_INITDIALOG:
        SendDlgItemMessage(dlg, 1003, BM_SETCHECK, g_music_on == 1, 0);
        SendDlgItemMessage(dlg, 1002, BM_SETCHECK, g_se_on == 1, 0);
        SendDlgItemMessage(dlg, 1004, BM_SETCHECK, g_skip_on == 1, 0);
        SendDlgItemMessage(dlg, 1005, BM_SETCHECK, g_auto_cursor == 1, 0);
        return TRUE;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDOK:
            g_music_on = SendDlgItemMessage(dlg, 1003, BM_GETCHECK, 0, 0) ? 1 : 0;
            g_se_on = SendDlgItemMessage(dlg, 1002, BM_GETCHECK, 0, 0) ? 1 : 0;
            g_skip_on = SendDlgItemMessage(dlg, 1004, BM_GETCHECK, 0, 0) ? 1 : 0;
            g_auto_cursor = SendDlgItemMessage(dlg, 1005, BM_GETCHECK, 0, 0) ? 1 : 0;
            EndDialog(dlg, 0);
            return TRUE;
        case IDCANCEL:
            EndDialog(dlg, 0);
            return TRUE;
        case 1002:
        case 1003:
        case 1004:
            return TRUE;
        }
        break;
    }
    return FALSE;
}
