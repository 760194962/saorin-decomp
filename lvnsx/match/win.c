/* Program entry and window */
#include "match.h"

extern char  g_enum_title[80];
extern char *g_window_title;
extern WORD  g_enum_count, g_enum_matches, g_instance_found;
extern HWND  g_existing_hwnd;

short sjis_strlen(BYTE *s);

/* EnumWindows callback: looks for a window whose title starts with ours */
// FUNCTION 0x404B90
BOOL CALLBACK enum_find_instance(HWND w, LPARAM lp)
{
    WORD same;
    short i;

    GetWindowText(w, g_enum_title, 80);
    g_enum_title[GetWindowTextLength(w)] = 0;
    same = 1;
    g_enum_count++;
    for (i = 0; sjis_strlen(g_window_title) > i; i++) {
        if (g_window_title[i] != g_enum_title[i]) {
            same = 0;
            break;
        }
    }
    if (same == 1) {
        g_enum_matches++;
        g_existing_hwnd = w;
        g_instance_found = 1;
    }
    return g_instance_found == 0;
}
