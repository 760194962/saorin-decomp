/* The program's entry: one instance only, the window, the 256-colour question, the message loop */
#include "match.h"

extern HWND   g_existing_hwnd;
extern char   g_class_name[], *g_window_title, *g_app_name;
void state_reset(void);
LRESULT CALLBACK WndProc(HWND w, UINT m, WPARAM wp, LPARAM lp);
void mem_init(void), mem_free_all(void);
void rect_set(RECT *r, int x, int y, int w, int h);
extern DWORD  g_wnd_style;
extern WNDENUMPROC g_enum_proc;
void input_poll(void);
extern WORD   g_instance_found, g_bar_h, g_screen_w, g_screen_h;
extern char   g_ask_256[], g_ask_reboot[];
extern HINSTANCE g_hinst;
BOOL CALLBACK enum_find_instance(HWND w, LPARAM lp);

// FUNCTION 0x404C30
int WINAPI WinMain(HINSTANCE inst, HINSTANCE prev, LPSTR cmd, int show)
{
    HWND w;
    WNDCLASSEX wc;
    int r;
    extern int q_1;
    HDC dc;
    extern int q_6,q_5,q_4,q_3,q_2;
    int cx;
    RECT rc;
    DEVMODE dm;
    MSG msg;
    extern int q_8,q_7;
    int cy;

    g_enum_proc = enum_find_instance;
    g_instance_found = 0;
    EnumWindows(enum_find_instance, 0);
    if (g_instance_found == 1) {
        if (IsIconic(g_existing_hwnd))
            ShowWindow(g_existing_hwnd, SW_RESTORE);
        SetForegroundWindow(g_existing_hwnd);
        return 0;
    }
    if (prev)
        return 0;
    mem_init();
    state_reset();
    wc.style = 0;
    wc.lpfnWndProc = WndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 4;
    wc.hInstance = inst;
    wc.hIcon = LoadIcon(inst, "MAX_ICON");
    wc.hIconSm = LoadIcon(inst, "MAX_ICON");
    wc.hCursor = LoadCursor(inst, "MAX_CURSOR");
    wc.hbrBackground = GetStockObject(NULL_BRUSH);
    wc.lpszClassName = g_class_name;
    wc.lpszMenuName = "MAX_MENU";
    wc.cbSize = sizeof(wc);
    if (!RegisterClassEx(&wc))
        return 0;
    g_bar_h = GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYMENU);
    g_screen_h = GetSystemMetrics(SM_CYSCREEN);
    g_screen_w = GetSystemMetrics(SM_CXSCREEN);
    g_wnd_style = WS_POPUP | WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX;
    rect_set(&rc, 0, 0, 640, 400);
    AdjustWindowRect(&rc, g_wnd_style, TRUE);
    cx = rc.right - rc.left;
    cy = rc.bottom - rc.top;
    w = CreateWindow(g_class_name, g_window_title, g_wnd_style, (g_screen_w - cx) / 2,
                     (g_screen_h - cy) / 2, cx, cy, NULL, NULL, inst, NULL);
    g_hinst = inst;
    dc = GetDC(w);
    if (GetDeviceCaps(dc, BITSPIXEL) > 8) {
        dm.dmBitsPerPel = 8;
        dm.dmFields = DM_BITSPERPEL;
        dm.dmSize = sizeof(dm);
        dm.dmDriverExtra = 0;
        r = ChangeDisplaySettings(&dm, CDS_TEST);
        if (r == DISP_CHANGE_SUCCESSFUL || r == DISP_CHANGE_RESTART) {
            if (MessageBox(g_hwnd, g_ask_256, g_app_name, MB_OKCANCEL | MB_ICONQUESTION) == IDOK) {
                if (r == DISP_CHANGE_RESTART) {
                    if (MessageBox(g_hwnd, g_ask_reboot, g_app_name, MB_OKCANCEL | MB_ICONQUESTION) == IDOK)
                        r = 0;
                }
                if (r == 0) {
                    if (ChangeDisplaySettings(&dm, CDS_UPDATEREGISTRY) == DISP_CHANGE_RESTART)
                        ExitWindowsEx(EWX_REBOOT, 0);
                }
            }
        }
    }
    ReleaseDC(w, dc);
    ShowWindow(w, show);
    UpdateWindow(w);
    SendMessage(w, WM_USER, 0, 0);
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
        input_poll();
    }
    mem_free_all();
    return msg.wParam;
}
