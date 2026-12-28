#include <windows.h>

int game_run();

extern int g_hwnd;

// FUNCTION 0x40EDB0
int game_thread(void)
{
    game_run();
    PostMessageA(g_hwnd, 2, 0, 0);
    return 0;
}

// FUNCTION 0x40EDD9
int nop_40edd9(void)
{
}

// FUNCTION 0x40EDE4
int return_0(void)
{
    return 0;
}
