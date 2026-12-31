/* The window procedure: the two picture buffers, the window sizes, the menu */
/* The unused declarations (zp, zq, p_, q_) only set the numbers the compiler gives to the names after them: equal choices between
 * registers and orders are settled by those numbers. zp has to stand before windows.h. */
extern int zp0,zp1,zp2,zp3,zp4,zp5,zp6,zp7,zp8,zp9,zp10,zp11,zp12,zp13,zp14,zp15,zp16,zp17,zp18,zp19,zp20,zp21,zp22,zp23,zp24,zp25,zp26,zp27,zp28;
#include <windows.h>
#include <mmsystem.h>
extern int zq0,zq1,zq2,zq3,zq4,zq5,zq6,zq7,zq8,zq9,zq10,zq11,zq12,zq13,zq14,zq15,zq16,zq17,zq18,zq19,zq20,zq21,zq22,zq23,zq24,zq25,zq26;
#include "match.h"
#include "state.h"

typedef struct { BYTE r, g, b, f; } Pal;
typedef struct { short w, h; } WndSize;

void    se_stop(void), se_play(WORD loops, WORD param);
extern Pal      g_pal_day[], g_pal_target[], g_pal_now[];
extern BITMAPINFO *g_lock, *g_front_bmi, *g_back_bmi, *g_back_bmi_alt;
int     game_init(void);
extern WORD     g_size_id, g_prev_size_id, g_menu_shown;
void    cd_stop(void), cd_play(BYTE n);
extern WndSize  g_wnd_sizes[8];
extern WORD     g_41C8D8, g_41C650, g_41C8D0, g_cd_wait, g_rand_used;
extern int      g_display_changed;
extern HANDLE   g_sem;
void    nop_40B850(void);
extern HINSTANCE g_hinst;
extern WORD     g_bpp, g_fade_steps, g_view_w, g_view_h, g_screen_w, g_screen_h, g_bar_h;
extern BITMAPINFOHEADER g_front_bmih, g_back_bmih;
extern char    *g_app_name, *g_about_text;
extern volatile WORD g_window_w, g_window_h;
extern WORD     g_music_on, g_se_on, g_mode, g_can_skip, g_input_flags, g_mouse_x, g_mouse_y, g_click_x, g_click_y;
extern char     g_msg_size[], g_msg_quit[];
extern BYTE    *g_lock_bits, *g_back_bits;
void    game_exit(char *msg);
extern WORD    *g_lock_pal, *g_back_pal_idx;
void    game_main(void);
HGLOBAL mem_alloc(DWORD size, char *tag);
extern DWORD    g_wnd_style;
void    pal_copy(Pal *d, Pal *s);
void    rect_set(RECT *r, int x, int y, int w, int h);
extern HPALETTE g_hpal;
BOOL CALLBACK config_dlg(HWND w, UINT m, WPARAM wp, LPARAM lp);

extern int p_0,p_1,p_2,p_3;
// FUNCTION 0x404F50
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    int win_w;
    extern int q_1;
    int w;
    PAINTSTRUCT ps;
    extern int q_3,q_2;
    RECT rc;
    int h;
    extern int q_8,q_7,q_6,q_5,q_4;
    HDC dc;
    extern int q_10,q_9;
    int i;
    DEVMODE dm;
    extern int q_15,q_14,q_13,q_12,q_11;
    HMENU menu;
    extern int q_20,q_19,q_18,q_17,q_16;
    int win_h;

    g_hwnd = hwnd;
    switch (msg) {
    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);

    case WM_CREATE: {
        HLOCAL hlp;
        LOGPALETTE *lp;

        dc = GetDC(hwnd);
        g_bpp = GetDeviceCaps(dc, BITSPIXEL);
        g_fade_steps = g_bpp > 8 ? 15 : 47;
        hlp = LocalAlloc(LMEM_MOVEABLE, 544);
        lp = (LOGPALETTE *)LocalLock(hlp);
        lp->palVersion = 0x300;
        lp->palNumEntries = 32;
        pal_copy((Pal *)lp->palPalEntry, g_pal_day);
        for (i = 16; i < 32; i++) {
            lp->palPalEntry[i].peRed = 0;
            lp->palPalEntry[i].peGreen = 0;
            lp->palPalEntry[i].peBlue = 0;
            lp->palPalEntry[i].peFlags = 1;
        }
        switch (0) { case 0: ; }        /* makes no code, but one more temporary: without it the next loop has 0 and 1 in each other's registers */
        pal_copy(g_pal_target, g_pal_day);
        pal_copy(g_pal_now, g_pal_day);
        for (i = 16; i < 32; i++) {
            g_pal_now[i].r = 0;
            g_pal_now[i].g = 0;
            g_pal_now[i].b = 0;
            g_pal_now[i].f = 1;
        }
        g_hpal = CreatePalette(lp);
        SetPaletteEntries(g_hpal, 0, 32, (PALETTEENTRY *)g_pal_now);
        LocalUnlock(hlp);
        LocalFree(hlp);
        g_front_bmih.biSize = sizeof(BITMAPINFOHEADER);
        g_front_bmih.biWidth = g_view_w;
        g_front_bmih.biHeight = g_view_h;
        g_front_bmih.biPlanes = 1;
        g_front_bmih.biBitCount = 8;
        g_front_bmih.biCompression = BI_RGB;
        g_front_bmih.biSizeImage = (g_view_w * 8 / 8 + 3) / 4 * g_view_h * 4;
        g_front_bmih.biXPelsPerMeter = 0;
        g_front_bmih.biYPelsPerMeter = 0;
        g_front_bmih.biClrUsed = 0;
        g_front_bmih.biClrImportant = 0;
        g_front_buffer = mem_alloc((g_view_w * 8 / 8 + 3) / 4 * g_view_h * 4 + 1064, "VmemDIB");
        g_lock = g_front_bmi = (BITMAPINFO *)mem_lock(g_front_buffer);
        g_lock_pal = (WORD *)((BYTE *)g_front_bmi + 40);
        g_lock_bits = (BYTE *)g_front_bmi + 40 + 1024;
        g_front_bmi->bmiHeader = g_front_bmih;
        g_back_bmih.biSize = sizeof(BITMAPINFOHEADER);
        g_back_bmih.biWidth = g_view_w;
        g_back_bmih.biHeight = g_view_h;
        g_back_bmih.biPlanes = 1;
        g_back_bmih.biBitCount = 8;
        g_back_bmih.biCompression = BI_RGB;
        g_back_bmih.biSizeImage = (g_view_w * 8 / 8 + 3) / 4 * g_view_h * 4;
        g_back_bmih.biXPelsPerMeter = 0;
        g_back_bmih.biYPelsPerMeter = 0;
        g_back_bmih.biClrUsed = 0;
        g_back_bmih.biClrImportant = 0;
        g_back_buffer = mem_alloc((g_view_w * 8 / 8 + 3) / 4 * g_view_h * 4 + 1064, "VbufDIB");
        g_back_bmi_alt = g_back_bmi = (BITMAPINFO *)mem_lock(g_back_buffer);
        g_back_pal_idx = (WORD *)((BYTE *)g_back_bmi_alt + 40);
        g_back_bits = (BYTE *)g_back_bmi + 40 + 1024;
        g_back_bmi->bmiHeader = g_back_bmih;
        for (i = 0; i < 32; i++)
            g_lock_pal[i] = i;
        for (; i < 256; i++)
            g_lock_pal[i] = 0;
        for (i = 0; i < 640 * 400; i++)
            g_lock_bits[i] = 0;
        mem_unlock(g_back_buffer);
        mem_unlock(g_front_buffer);
        menu = GetMenu(g_hwnd);
        for (i = 0;; i++) {
            if (!EnumDisplaySettings(NULL, i, &dm)) {
                EnableMenuItem(menu, 40000, MF_GRAYED | MF_DISABLED);
                break;
            }
            if (dm.dmPelsWidth == 640 && dm.dmPelsHeight == 480) {
                EnableMenuItem(menu, 40000, MF_ENABLED);
                break;
            }
        }
        for (i = 0; i < 8; i++) {
            if (g_wnd_sizes[i].w > g_screen_w || g_wnd_sizes[i].h > g_screen_h)
                EnableMenuItem(menu, 40001 + i, MF_GRAYED | MF_DISABLED);
        }
        EnableMenuItem(menu, 40030, MF_GRAYED | MF_DISABLED);
        g_size_id = 40003;
        CheckMenuItem(menu, 40003, MF_CHECKED);
        g_display_changed = 0;
        ReleaseDC(g_hwnd, dc);
        InvalidateRect(g_hwnd, NULL, FALSE);
        break;
    }

    case WM_SIZE:
        if (g_size_id != 40000) {
            g_window_w = LOWORD(lParam);
            g_window_h = HIWORD(lParam);
            g_size_id = 40009;
            for (i = 0; i < 8; i++) {
                if (g_wnd_sizes[i].w == g_window_w && g_wnd_sizes[i].h == g_window_h)
                    g_size_id = 40001 + i;
            }
        }
        InvalidateRect(hwnd, NULL, FALSE);
        break;

    case WM_ACTIVATE:
        if (g_display_changed == 1) {
            g_display_changed = 0;
            PostMessage(hwnd, WM_DISPLAYCHANGE, 0, 0);
        }
        return DefWindowProc(g_hwnd, msg, wParam, lParam);

    case WM_PAINT:
        BeginPaint(hwnd, &ps);
        if (g_bpp > 8)
            SetPaletteEntries(g_hpal, 0, 32, (PALETTEENTRY *)g_pal_now);
        SelectPalette(ps.hdc, g_hpal, FALSE);
        RealizePalette(ps.hdc);
        g_lock = (BITMAPINFO *)mem_lock(g_front_buffer);
        g_lock_bits = (BYTE *)g_lock + 40 + 1024;
        if (g_size_id == 40000) {
            SetDIBitsToDevice(ps.hdc, 0, 0, 640, 400, 0, 0, 0, 400, g_lock_bits, g_lock, DIB_PAL_COLORS);
            mem_unlock(g_front_buffer);
            PatBlt(ps.hdc, 0, 400, 640, 80, BLACKNESS);
            EndPaint(g_hwnd, &ps);
        } else {
            if (g_size_id == 40003)
                SetDIBitsToDevice(ps.hdc, 0, 0, g_view_w, g_view_h, 0, 0, 0, g_view_h, g_lock_bits, g_lock, DIB_PAL_COLORS);
            else
                StretchDIBits(ps.hdc, 0, 0, g_window_w, g_window_h, 0, 0, g_view_w, g_view_h, g_lock_bits, g_lock, DIB_PAL_COLORS, SRCCOPY);
            mem_unlock(g_front_buffer);
            EndPaint(g_hwnd, &ps);
        }
        break;

    case WM_ACTIVATEAPP:
        if (g_size_id == 40000 && !wParam)
            SendMessage(hwnd, WM_COMMAND, 40003, 0);
        return DefWindowProc(g_hwnd, msg, wParam, lParam);

    case WM_DISPLAYCHANGE:
        if (IsIconic(hwnd) != 1) {
            g_bar_h = GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYMENU);
            g_screen_h = GetSystemMetrics(SM_CYSCREEN);
            g_screen_w = GetSystemMetrics(SM_CXSCREEN);
            if (g_size_id != 40000) {
                menu = GetMenu(g_hwnd);
                for (i = 0; i < 8; i++) {
                    if (g_wnd_sizes[i].w > g_screen_w || g_wnd_sizes[i].h > g_screen_h)
                        EnableMenuItem(menu, 40001 + i, MF_GRAYED | MF_DISABLED);
                    else
                        EnableMenuItem(menu, 40001 + i, MF_ENABLED);
                }
                if (g_prev_size_id == 40009)
                    SendMessage(hwnd, WM_COMMAND, 40003, 0);
            }
        } else {
            g_display_changed = 1;
        }
        return DefWindowProc(g_hwnd, msg, wParam, lParam);

    case WM_NCHITTEST: {
        int r;

        r = DefWindowProc(hwnd, msg, wParam, lParam);
        if (g_size_id == 40000) {
            if (r == HTMENU) {
                if (g_menu_shown == 0) {
                    g_menu_shown = 1;
                    DrawMenuBar(g_hwnd);
                    return r;
                }
            } else if (r == HTCLIENT) {
                g_menu_shown = 0;
                DrawMenuBar(g_hwnd);
            }
        }
        return r;
    }

    case WM_NCPAINT:
        if (g_size_id == 40000 && g_menu_shown == 0) {
            dc = GetWindowDC(hwnd);
            PatBlt(dc, 0, 0, GetSystemMetrics(SM_CXFIXEDFRAME) * 2 + 640,
                   GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYFIXEDFRAME) + GetSystemMetrics(SM_CYMENU), BLACKNESS);
            ReleaseDC(g_hwnd, dc);
        } else {
            return DefWindowProc(hwnd, msg, wParam, lParam);
        }
        break;

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case 40000:
            if (g_size_id == 40000)
                break;
            dm.dmSize = sizeof(DEVMODE);
            dm.dmDriverExtra = 0;
            dm.dmPelsWidth = 640;
            dm.dmPelsHeight = 480;
            dm.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT;
            g_prev_size_id = g_size_id;
            g_size_id = 40000;
            if (ChangeDisplaySettings(&dm, 0) == DISP_CHANGE_SUCCESSFUL) {
                if (IsZoomed(g_hwnd) == 1)
                    ShowWindow(g_hwnd, SW_SHOWNORMAL);
                SetWindowPos(g_hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
                w = GetSystemMetrics(SM_CXFIXEDFRAME) * 2 + 640;
                h = GetSystemMetrics(SM_CYFIXEDFRAME) * 2 + 480 + GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYMENU);
                rect_set(&rc, 0, 0, w, h);
                g_window_w = 640;
                g_window_h = 400;
                MoveWindow(g_hwnd, -GetSystemMetrics(SM_CXFIXEDFRAME),
                           -(GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYFIXEDFRAME)), w, h, TRUE);
                InvalidateRect(g_hwnd, NULL, FALSE);
                g_menu_shown = 0;
                menu = GetMenu(g_hwnd);
                CheckMenuItem(menu, g_prev_size_id, MF_UNCHECKED);
                CheckMenuItem(menu, g_size_id, MF_CHECKED);
            } else {
                g_size_id = g_prev_size_id;
            }
            g_prev_size_id = 40009;
            break;
        case 40001:
        case 40002:
        case 40003:
        case 40004:
        case 40005:
        case 40006:
        case 40007:
        case 40008:
            if (g_size_id == LOWORD(wParam))
                break;
            menu = GetMenu(hwnd);
            if (g_size_id == 40000) {
                CheckMenuItem(menu, 40000, MF_UNCHECKED);
                g_prev_size_id = LOWORD(wParam);
                g_size_id = 40009;
                SetWindowPos(g_hwnd, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
                ChangeDisplaySettings(NULL, 0);
                g_size_id = 40003;
                g_prev_size_id = 40009;
            }
            w = win_w = g_wnd_sizes[LOWORD(wParam) - 40001].w;
            win_h = g_wnd_sizes[LOWORD(wParam) - 40001].h;
            h = win_h;
            if (g_screen_w >= w && g_screen_h >= h) {
                g_window_w = 0;
                g_window_h = 0;
                CheckMenuItem(menu, g_size_id, MF_UNCHECKED);
                g_size_id = wParam;
                CheckMenuItem(menu, LOWORD(wParam), MF_CHECKED);
                rect_set(&rc, 0, 0, win_w, win_h);
                AdjustWindowRect(&rc, g_wnd_style, TRUE);
                win_w = rc.right - rc.left;
                win_h = rc.bottom - rc.top;
                MoveWindow(g_hwnd, (g_screen_w - win_w) / 2, (g_screen_h - win_h) / 2, win_w, win_h, TRUE);
                while (g_window_w == 0 && g_window_h == 0)
                    ;
                if (g_window_w != w || g_window_h != h) {
                    g_size_id = (WORD)wParam;
                    win_w = w + win_w - g_window_w;
                    win_h = h + win_h - g_window_h;
                    MoveWindow(g_hwnd, (g_screen_w - win_w) / 2, (g_screen_h - win_h) / 2, win_w, win_h, TRUE);
                }
                InvalidateRect(g_hwnd, NULL, FALSE);
            } else {
                MessageBox(g_hwnd, g_msg_size, g_app_name, MB_ICONHAND);
            }
            break;
        case 40020: {
            short old_music, old_se, now_music, now_se;
            WORD track;

            if (g_41C8D8)
                break;
            g_41C8D8++;
            WaitForSingleObject(g_sem, INFINITE);
            old_music = g_music_on;
            old_se = g_se_on;
            DialogBox(g_hinst, "MAX_DIALOG", g_hwnd, config_dlg);
            now_music = g_music_on;
            now_se = g_se_on;
            nop_40B850();
            if (old_music != g_music_on) {
                track = g_state.cd_no;
                g_music_on = old_music;
                cd_stop();
                g_music_on = now_music;
                cd_play((BYTE)track);
            }
            if (old_se != g_se_on) {
                g_se_on = old_se;
                se_stop();
                g_se_on = now_se;
                if (g_state.se_loops != 1)
                    se_play(g_state.se_loops, g_state.se_param);
            }
            ReleaseSemaphore(g_sem, 1, NULL);
            g_41C8D8--;
            break;
        }
        case 40030:
            if (g_mode == 4 && g_can_skip == 1)
                g_skip = 1;
            break;
        case 40040:
            MessageBox(hwnd, g_about_text, g_app_name, MB_ICONINFORMATION);
            break;
        case 40050:
            if (MessageBox(hwnd, g_msg_quit, g_app_name, MB_OKCANCEL | MB_ICONQUESTION) == IDOK)
                game_exit(NULL);
            break;
        }
        break;

    case WM_SYSCOMMAND:
        if (wParam == SC_CLOSE) {
            if (MessageBox(hwnd, g_msg_quit, g_app_name, MB_OKCANCEL | MB_ICONQUESTION) == IDOK)
                game_exit(NULL);
            break;
        }
        return DefWindowProc(hwnd, msg, wParam, lParam);

    case WM_TIMER:
        g_41C650++;
        if (g_cd_wait > 0)
            g_cd_wait--;
        if (g_rand_used > 0)
            g_rand_used--;
        if (g_41C8D0 > 0)
            g_41C8D0--;
        break;

    case WM_MENUSELECT:
        if (g_size_id == 40000 && g_menu_shown == 0) {
            g_menu_shown = 1;
            DrawMenuBar(hwnd);
        }
        return DefWindowProc(g_hwnd, msg, wParam, lParam);

    case WM_MOUSEMOVE:
        g_mouse_x = LOWORD(lParam);
        g_mouse_y = HIWORD(lParam);
        break;

    case WM_LBUTTONUP:
        g_click_x = LOWORD(lParam);
        g_click_y = HIWORD(lParam);
        g_input_flags |= 0x20;
        break;

    case WM_RBUTTONUP:
        g_click_x = LOWORD(lParam);
        g_click_y = HIWORD(lParam);
        g_input_flags |= 0x10;
        break;

    case WM_QUERYNEWPALETTE:
        dc = GetDC(hwnd);
        SelectPalette(dc, g_hpal, FALSE);
        if (RealizePalette(dc))
            InvalidateRect(g_hwnd, NULL, FALSE);
        ReleaseDC(g_hwnd, dc);
        break;

    case WM_PALETTECHANGED:
        if ((WORD)hwnd == (WORD)wParam)
            break;
        dc = GetDC(hwnd);
        SelectPalette(dc, g_hpal, FALSE);
        if (RealizePalette(dc))
            UpdateColors(dc);
        ReleaseDC(g_hwnd, dc);
        break;

    case MM_WOM_DONE:
        if (g_state.se_playing == 1)
            se_stop();
        break;

    case WM_USER:
        if (game_init() == 1)
            game_main();
        /* fall through */

    case WM_DESTROY:
        game_exit(NULL);
        break;
    }
    return 0;
}
