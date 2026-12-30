#include "match3.h"

// FUNCTION 0x40C2C0
void wait_ticks(short n)
{
    DWORD t0;

    if (n) {
        t0 = GetTickCount();
        do {
            pump_messages();
        } while (abs(GetTickCount() - t0) <= n * 10 && g_skip != 1);
    }
}

// FUNCTION 0x40C320
void wait_since(DWORD t0, short n)
{
    do {
        pump_messages();
    } while (abs(GetTickCount() - t0) <= n * 10 && g_skip != 1);
}

// FUNCTION 0x40C3C0
void wait_confirm(void)
{
    g_input_flags &= ~0x60;
    while (!(g_input_flags & 0x60))
        pump_messages();
    g_input_flags &= ~0x60;
}

