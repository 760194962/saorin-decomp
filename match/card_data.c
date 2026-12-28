#include <windows.h>

int file_load();
int pak_load();
int pal_apply();
int pal_load();
int str_printf();
int wave_free();
int wave_load();
int card_load_wave(int a1, int a2);

extern int g_card_spr;
extern int g_card_cip_mem;
extern int g_card_cip;
extern int g_card_back_cip;
extern int g_card_back_mem;
extern int g_card_back_cip_mem;
extern int g_card_spr_mem;
extern int g_card_back_map;
extern int g_card_se_move[];
extern int g_card_se_pick;
extern int g_card_se_open;
extern int g_card_se_hit;

// FUNCTION 0x41F0F0
int card_data_init(void)
{
    g_card_back_mem = 0;
    g_card_back_map = 0;
    g_card_back_cip_mem = 0;
    g_card_back_cip = 0;
    g_card_spr_mem = 0;
    g_card_spr = 0;
    g_card_cip_mem = 0;
    g_card_cip = 0;
}

// FUNCTION 0x41F14B
int card_data_load(void)
{
    if (pak_load("breakdwn.pak", "brkback.mpi", 1, (int)&g_card_back_mem)) {
        g_card_back_map = GlobalLock(g_card_back_mem);
    }
    if (pak_load("breakdwn.pak", "brkback.cip", 1, (int)&g_card_back_cip_mem)) {
        g_card_back_cip = GlobalLock(g_card_back_cip_mem);
    }
    pal_load("breakdwn.pak", "brkback.c16");
    if (pak_load("breakdwn.pak", "brkcard.spr", 1, (int)&g_card_spr_mem)) {
        g_card_spr = GlobalLock(g_card_spr_mem);
    }
    if (pak_load("breakdwn.pak", "brkcard.cip", 1, (int)&g_card_cip_mem)) {
        g_card_cip = GlobalLock(g_card_cip_mem);
    }
    pal_load("breakdwn.pak", "brkcard.c16");
    pal_load("breakdwn.pak", "brksys.c16");
    pal_apply();
    g_card_se_move[0] = card_load_wave(6, 1);
    g_card_se_pick = card_load_wave(7, 1);
    g_card_se_open = card_load_wave(11, 1);
    g_card_se_hit = card_load_wave(12, 1);
}

// FUNCTION 0x41F29D
int card_data_free(void)
{
    int p;

    if (g_card_back_mem) {
        GlobalUnlock(g_card_back_mem);
        GlobalFree(g_card_back_mem);
        g_card_back_mem = 0;
        g_card_back_map = 0;
    }
    if (g_card_back_cip_mem) {
        GlobalUnlock(g_card_back_cip_mem);
        GlobalFree(g_card_back_cip_mem);
        g_card_back_cip_mem = 0;
        g_card_back_cip = 0;
    }
    if (g_card_spr_mem) {
        GlobalUnlock(g_card_spr_mem);
        GlobalFree(g_card_spr_mem);
        g_card_spr_mem = 0;
        g_card_spr = 0;
    }
    if (g_card_cip_mem) {
        GlobalUnlock(g_card_cip_mem);
        GlobalFree(g_card_cip_mem);
        g_card_cip_mem = 0;
        g_card_cip = 0;
    }
    for (p = 0; p < 10; p++) {
        wave_free(g_card_se_move[p]);
    }
}

// FUNCTION 0x41F3C0
int card_load_wave(int a1, int a2)
{
    int p[50];
    int a;

    str_printf((int)p, "doz%03d.wav", a1);
    a = wave_load("pcm.pak", (int)p, a2);
    return a;
}

// FUNCTION 0x41F412
int card_ini_load(void)
{
    int p;
    int a;

    if (file_load("breakdwn.ini", (int)&a)) {
        p = GlobalLock(a);
        GlobalUnlock(a);
        GlobalFree(a);
    }
}

// FUNCTION 0x41F45A
int card_ini_save(void)
{
}
