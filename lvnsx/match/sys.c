#include "match.h"

typedef struct {
    HGLOBAL h;
    DWORD   size;
    char    tag[20];
} MemSlot;

extern short    g_mem_count;
extern MemSlot  g_mem_table[256];
extern HPALETTE g_hpal;
extern WORD     g_mouse_x, g_mouse_y, g_input_flags;

extern WORD g_size_id;

void game_exit(char *msg);
void input_poll(void);
void cd_poll(void);
int  mem_free(HGLOBAL h);
void game_free(void);
void input_clear(void);
int  lfg_decode(char *bits, char *head, void *src, int w, int h, int x, short y, int trans);

// FUNCTION 0x409900
int lfg_draw(HGLOBAL dst, HGLOBAL src, int x, short y)
{
    char *s, *d, *bits, *head;
    int   r;

    s = mem_lock(src);
    d = mem_lock(dst);
    bits = d + 0x428;
    head = d + 0x28;
    r = lfg_decode(bits, head, s, 640, 400, x, y, 1);
    mem_unlock(dst);
    mem_unlock(src);
    return r;
}

// FUNCTION 0x40BBB0
void game_exit(char *msg)
{
    if (msg)
        MessageBox(g_hwnd, msg, "\217I\227\271\202\265\202\334\202\267", MB_ICONHAND);  /* 終了します */
    if (g_size_id == 40000)             /* the menu's "Full Screen" */
        ChangeDisplaySettings(0, 0);
    DeleteObject(g_hpal);
    mem_free(g_back_buffer);
    mem_free(g_front_buffer);
    PostQuitMessage(0);
    game_free();
    exit(1);
}

// FUNCTION 0x40BC30
int pump_messages(void)
{
    MSG m;
    int quit = 0;

    if (PeekMessage(&m, 0, 0, 0, PM_NOREMOVE)) {
        if (m.message == WM_QUIT) {
            game_exit(0);
            quit = 1;
        } else {
            quit = 0;
            PeekMessage(&m, 0, 0, 0, PM_REMOVE);
            TranslateMessage(&m);
            DispatchMessage(&m);
            input_poll();
        }
    }
    cd_poll();
    return quit;
}

// FUNCTION 0x40BFA0
void screen_clear_front(HGLOBAL h)
{
    char *p;

    p = (char *)mem_lock(h) + 0x428;
    __asm {
        pushfd
        pushad
        cld
        mov ecx, 0xFA00
        mov edi, p
        xor eax, eax
        rep stosd
        popad
        popfd
    }
    mem_unlock(h);
    InvalidateRect(g_hwnd, 0, 0);
    UpdateWindow(g_hwnd);
}

// FUNCTION 0x40C000
void buffer_clear(HGLOBAL h)
{
    char *p;

    p = (char *)mem_lock(h) + 0x428;
    __asm {
        pushfd
        pushad
        cld
        mov ecx, 0xFA00
        mov edi, p
        xor eax, eax
        rep stosd
        popad
        popfd
    }
    mem_unlock(h);
}

// FUNCTION 0x40C050
void buffer_copy(HGLOBAL d, HGLOBAL s)
{
    char *dst, *src;

    dst = (char *)mem_lock(d) + 0x428;
    src = (char *)mem_lock(s) + 0x428;
    __asm {
        pushfd
        pushad
        cld
        mov ecx, 0xFA00
        mov edi, dst
        mov esi, src
        rep movsd
        popad
        popfd
    }
    mem_unlock(d);
    mem_unlock(s);
}

extern int ctx_wait_since_key_0,ctx_wait_since_key_1,ctx_wait_since_key_2,ctx_wait_since_key_3,ctx_wait_since_key_4,ctx_wait_since_key_5,ctx_wait_since_key_6;

// FUNCTION 0x40C360
short wait_since_key(int t, short n)
{
    short hit;

    hit = 0;
    do {
        pump_messages();
        if (g_input_flags & 0x30) {
            hit = 1;
            input_clear();
            break;
        }
        if (abs((int)GetTickCount() - t) > n * 10)
            break;
    } while (g_skip != 1);
    return hit;
}

// FUNCTION 0x40C3F0
void mouse_move(WORD x, WORD y)
{
    POINT p;

    p.x = x;
    p.y = y;
    ClientToScreen(g_hwnd, &p);
    SetCursorPos(p.x, p.y);
    g_mouse_x = x;
    g_mouse_y = y;
}

/* Keeps the low two bits of every pixel: colours 0-3 */
// FUNCTION 0x4092D0
void buffer_mask(HGLOBAL h)
{
    char *p;

    p = (char *)mem_lock(h) + 0x428;
    __asm {
        pushfd
        pushad
        cld
        mov ecx, 0xFA00
        mov edi, p
        mov eax, 03030303h
    L1:
        and [edi], eax
        add edi, 4
        loop L1
        popad
        popfd
    }
    mem_unlock(h);
}

// FUNCTION 0x40B360
void nop_40B360(void)
{
}

// FUNCTION 0x40B850
void nop_40B850(void)
{
}

// FUNCTION 0x40C310
DWORD tick_now(void)
{
    return GetTickCount();
}

// FUNCTION 0x40C570
void nop_40C570(void)
{
}
