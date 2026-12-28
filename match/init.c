#include <windows.h>

int font_release();
int game_thread();
int layer_free_all();
int layer_init();
int pal_exit();
int pal_init();
int pic_free_all();
int pic_init();
int screen_init_dib();
int sound_exit();
int sound_init();
int text_reset();
int window_center();
int nop_41f71a(void);
int nop_41f725(void);
int nop_41f730(void);
int nop_41f73b(void);

extern int g_hwnd;
extern char g_clear_color;
extern int g_pal_sem;
extern int g_key_sem;
extern int g_text_dc;
extern int g_screen_mem;
extern int g_thread;
extern int g_screen;
extern int g_unused_45ab64;
extern int g_screen_copy;
extern int g_screen_w;
extern int g_screen_h;
extern int g_wave_sem;
extern int g_no_flip;
extern int g_screen_copy_mem;

// FUNCTION 0x41F550
int on_create(int a1)
{
    int p;

    g_hwnd = a1;
    g_screen_w = 640;
    g_screen_h = 480;
    g_key_sem = CreateSemaphoreA(0, 1, 1, "key_semaho");
    g_pal_sem = CreateSemaphoreA(0, 1, 1, "palette_semaho");
    g_wave_sem = CreateSemaphoreA(0, 1, 1, "pcm_semaho");
    g_no_flip = 0;
    g_unused_45ab64 = 0;
    g_text_dc = GetDC(g_hwnd);
    sound_init(g_hwnd);
    g_screen_mem = GlobalAlloc(8258, g_screen_h * g_screen_w);
    g_screen = GlobalLock(g_screen_mem);
    g_clear_color = 0;
    g_screen_copy_mem = 0;
    g_screen_copy = 0;
    screen_init_dib();
    pal_init(g_text_dc);
    text_reset();
    layer_init();
    pic_init();
    window_center();
    nop_41f71a();
    nop_41f725();
    nop_41f730();
    SetTimer(g_hwnd, 1, 1000, 0);
    g_thread = CreateThread(0, 0, (int)game_thread, 0, 0, (int)&p);
}

// FUNCTION 0x41F69F
int on_destroy(void)
{
    KillTimer(g_hwnd, 1);
    nop_41f73b();
    pic_free_all();
    layer_free_all();
    font_release();
    pal_exit(g_text_dc);
    GlobalUnlock(g_screen_mem);
    GlobalFree(g_screen_mem);
    sound_exit(g_hwnd);
    ReleaseDC(g_hwnd, g_text_dc);
    PostQuitMessage(0);
}

// FUNCTION 0x41F71A
int nop_41f71a(void)
{
}

// FUNCTION 0x41F725
int nop_41f725(void)
{
}

// FUNCTION 0x41F730
int nop_41f730(void)
{
}

// FUNCTION 0x41F73B
int nop_41f73b(void)
{
}
