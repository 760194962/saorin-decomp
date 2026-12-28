#include <windows.h>

int cd_check_loop();
int input_update();
int on_char();
int on_command();
int on_create();
int on_destroy();
int pal_realize();
int window_create(void);
int window_measure(void);
int __stdcall window_proc(int a1, unsigned a2, int a3, int a4);

extern int g_app_title;
extern int g_other_window;
extern int g_other_found;
extern int g_hwnd;
extern int g_instance;
extern int g_find_proc;
extern int g_frame_h;
extern int g_frame_w;
extern int g_screen_w;
extern int g_caption_h;
extern int g_menubar_h;
extern int g_screen_h;
extern int g_desktop_h;
extern int g_desktop_w;
extern int g_lup_y;
extern int g_lup_x;
extern int g_rdown_y;
extern int g_rdown_x;
extern int g_lbutton;
extern int g_text_dc;
extern int g_wave_busy;
extern int g_client_w;
extern int g_client_h;
extern int g_redraw;
extern int g_mouse_y;
extern int g_mouse_x;
extern int g_ldown_y;
extern int g_ldown_x;
extern int g_state;
extern int g_rbutton;
extern int g_rup_y;
extern int g_rup_x;

// FUNCTION 0x41AB50
int __stdcall find_window_proc(int a1, int a2)
{
    short p;
    short a;
    int b;
    char c[84];

    GetWindowTextA(a1, (int)c, 80);
    b = GetWindowTextLengthA(a1);
    c[b] = 0;
    a = 1;
    for (p = 0; lstrlenA(((char *)g_app_title)) > p; p++) {
        if (((char *)g_app_title)[p] != c[p]) {
            a = 0;
            break;
        }
    }
    if (a == 1) {
        g_other_window = a1;
        g_other_found = 1;
    }
    return !g_other_found ? 1 : 0;
}

// フレームウィンドウの作成に失敗しました。
// フレームウィンドウの作成に失敗しました。
// FUNCTION 0x41AC1E
int __stdcall WinMain(int a1, int a2, int a3, int a4)
{
    int p[5];
    int a[2];

    g_other_found = 0;
    g_find_proc = find_window_proc;
    EnumWindows(g_find_proc, 0);
    if (g_other_found == 1) {
        SetForegroundWindow(g_other_window);
        return 0;
    }
    g_instance = a1;
    if (!window_create()) {
        MessageBoxA(g_hwnd, "\x83t\x83\x8c\x81[\x83\x80\x83" "E\x83" "B\x83\x93\x83h\x83" "E\x82\xcc\x8d\xec\x90\xac\x82\xc9\x8e\xb8\x94s\x82\xb5\x82\xdc\x82\xb5\x82\xbd\x81" "B", "Error", 0);
        return 0;
    }
    while (GetMessageA((int)a, 0, 0, 0)) {
        TranslateMessage((int)a);
        DispatchMessageA((int)a);
    }
    return p[0];
}

// FUNCTION 0x41ACDD
int window_create(void)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int g;
    int h;
    int i;
    int j;
    int k;

    j = 32;
    i = window_proc;
    h = 0;
    g = 4;
    f = g_instance;
    e = LoadIconA(g_instance, "IDI_SAORIN");
    p = LoadIconA(g_instance, "IDI_SAORIN");
    d = LoadCursorA(0, 32512);
    c = GetStockObject(4);
    b = 101;
    a = "LEAF";
    k = 48;
    if (!(unsigned short)RegisterClassExA((int)&k)) {
        return 0;
    }
    g_hwnd = CreateWindowExA(0, "LEAF", g_app_title, 0x2cf0000, 0, 0, GetSystemMetrics(0), GetSystemMetrics(1), 0, 0, g_instance, 0);
    if (!g_hwnd) {
        return 0;
    }
    UpdateWindow(g_hwnd);
    return 1;
}

// FUNCTION 0x41ADEC
int window_center(void)
{
    int p;
    int a;
    int b;
    int c;

    window_measure();
    p = g_frame_w * 2 + g_screen_w;
    a = g_frame_h * 2 + g_screen_h + g_menubar_h + g_caption_h;
    b = g_desktop_w - p;
    c = g_desktop_h - a;
    if (b >= 0) {
        b >>= 1;
    } else {
        b = -(-b >> 1);
    }
    if (c >= 0) {
        c >>= 1;
    } else {
        c = -g_frame_h;
    }
    SetWindowPos(g_hwnd, 0, b, c, p, a, 64);
}

// FUNCTION 0x41AE9E
int window_measure(void)
{
    g_frame_w = GetSystemMetrics(32);
    g_frame_h = GetSystemMetrics(33);
    g_caption_h = GetSystemMetrics(4);
    g_menubar_h = GetSystemMetrics(15);
    g_desktop_w = GetSystemMetrics(0);
    g_desktop_h = GetSystemMetrics(1);
}

// さおりんと一緒
// さおりんと一緒を終了しますか？
// FUNCTION 0x41AEF7
int __stdcall window_proc(int a1, unsigned a2, int a3, int a4)
{
    int p[16];
    int a;

    switch (a2) {
    case 1:
        on_create(a1, a3, a4);
        break;
    case 2:
        on_destroy(a3, a4);
        break;
    case 16:
        if (g_state == 11) {
            g_state = 9;
        } else if (MessageBoxA(g_hwnd, "\x82\xb3\x82\xa8\x82\xe8\x82\xf1\x82\xc6\x88\xea\x8f\x8f\x82\xf0\x8fI\x97\xb9\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81H", "\x82\xb3\x82\xa8\x82\xe8\x82\xf1\x82\xc6\x88\xea\x8f\x8f", 1) == 1) {
            g_state = 9;
        }
        break;
    case 273:
        on_command(a3, a4);
        break;
    case 258:
        on_char(a3, a4);
        break;
    case 15:
        a = BeginPaint(g_hwnd, (int)p);
        EndPaint(g_hwnd, (int)p);
        g_redraw = 1;
        break;
    case 5:
        if (a4 & 65535) {
            g_client_w = a4 & 65535;
        }
        if ((unsigned short)((unsigned)a4 >> 16 & 65535)) {
            g_client_h = (unsigned short)((unsigned)a4 >> 16 & 65535);
        }
        g_redraw = 1;
        break;
    case 957:
        g_wave_busy = 0;
        break;
    case 6:
        break;
    case 275:
        cd_check_loop(g_hwnd);
        break;
    case 512:
        g_mouse_x = a4 & 65535;
        g_mouse_y = (unsigned short)((unsigned)a4 >> 16 & 65535);
        if (a3 & 1) {
            g_lbutton = 1;
        } else {
            g_lbutton = 0;
        }
        if (a3 & 2) {
            g_rbutton = 1;
        } else {
            g_rbutton = 0;
        }
        if (a3 & 3) {
            input_update();
        }
        break;
    case 517:
        g_rbutton = 0;
        g_rup_x = a4 & 65535;
        g_rup_y = (unsigned short)((unsigned)a4 >> 16 & 65535);
        g_mouse_x = a4 & 65535;
        g_mouse_y = (unsigned short)((unsigned)a4 >> 16 & 65535);
        input_update();
        break;
    case 514:
        g_lbutton = 0;
        g_lup_x = a4 & 65535;
        g_lup_y = (unsigned short)((unsigned)a4 >> 16 & 65535);
        g_mouse_x = a4 & 65535;
        g_mouse_y = (unsigned short)((unsigned)a4 >> 16 & 65535);
        input_update();
        break;
    case 516:
        g_rbutton = 1;
        g_rdown_x = a4 & 65535;
        g_rdown_y = (unsigned short)((unsigned)a4 >> 16 & 65535);
        g_mouse_x = a4 & 65535;
        g_mouse_y = (unsigned short)((unsigned)a4 >> 16 & 65535);
        input_update();
        break;
    case 513:
        g_lbutton = 1;
        g_ldown_x = a4 & 65535;
        g_ldown_y = (unsigned short)((unsigned)a4 >> 16 & 65535);
        g_mouse_x = a4 & 65535;
        g_mouse_y = (unsigned short)((unsigned)a4 >> 16 & 65535);
        input_update();
        break;
    case 256:
    case 257:
        input_update();
        break;
    case 783:
    case 785:
        pal_realize(g_text_dc);
        break;
    default:
        return DefWindowProcA(a1, a2, a3, a4);
    }
    return 0;
}
