#include <windows.h>

int menu_main();
int rnd();

extern int g_state;

// FUNCTION 0x406720
int game_run(void)
{
    g_state = 8;
    rnd(1);
    menu_main();
}
