#include <windows.h>

int  file_load(char *name, HGLOBAL *h);
void file_save(char *name, void *p, int size, int n);
int pak_load();
int pal_apply();
int pal_load();
int str_printf();
int wave_free();
int wave_load();
int race_load_wave(int a1, int a2);

extern int g_race_cip_mem;
extern int g_race_cip;
extern int g_race_back_cip;
extern int g_race_spr;
extern int g_race_spr_mem;
extern int g_race_back_cip_mem;
extern int g_race_back_mem;
extern int g_race_back_map;
extern int g_race_se_move[];
extern int g_race_se_coin;
extern int g_race_se_start;
extern int g_race_se_count;
extern int g_race_se_go;
extern int g_money;
extern int g_bets[];

// FUNCTION 0x404D00
int race_data_init(void)
{
    g_race_back_mem = 0;
    g_race_back_map = 0;
    g_race_back_cip_mem = 0;
    g_race_back_cip = 0;
    g_race_spr_mem = 0;
    g_race_spr = 0;
    g_race_cip_mem = 0;
    g_race_cip = 0;
}

// FUNCTION 0x404D5B
int race_data_load(void)
{
    if (pak_load("namahamu.pak", "namaback.mpi", 1, (int)&g_race_back_mem)) {
        g_race_back_map = GlobalLock(g_race_back_mem);
    }
    if (pak_load("namahamu.pak", "namaback.cip", 1, (int)&g_race_back_cip_mem)) {
        g_race_back_cip = GlobalLock(g_race_back_cip_mem);
    }
    pal_load("namahamu.pak", "namaback.c16");
    if (pak_load("namahamu.pak", "namahamu.spr", 1, (int)&g_race_spr_mem)) {
        g_race_spr = GlobalLock(g_race_spr_mem);
    }
    if (pak_load("namahamu.pak", "namahamu.cip", 1, (int)&g_race_cip_mem)) {
        g_race_cip = GlobalLock(g_race_cip_mem);
    }
    pal_load("namahamu.pak", "namahamu.c16");
    pal_load("namahamu.pak", "namasys.c16");
    pal_apply();
    g_race_se_move[0] = race_load_wave(6, 1);
    g_race_se_coin = race_load_wave(5, 1);
    g_race_se_start = race_load_wave(7, 1);
    g_race_se_count = race_load_wave(8, 1);
    g_race_se_go = race_load_wave(9, 1);
}

// FUNCTION 0x404EBE
int race_data_free(void)
{
    int p;

    if (g_race_back_mem) {
        GlobalUnlock(g_race_back_mem);
        GlobalFree(g_race_back_mem);
        g_race_back_mem = 0;
        g_race_back_map = 0;
    }
    if (g_race_back_cip_mem) {
        GlobalUnlock(g_race_back_cip_mem);
        GlobalFree(g_race_back_cip_mem);
        g_race_back_cip_mem = 0;
        g_race_back_cip = 0;
    }
    if (g_race_spr_mem) {
        GlobalUnlock(g_race_spr_mem);
        GlobalFree(g_race_spr_mem);
        g_race_spr_mem = 0;
        g_race_spr = 0;
    }
    if (g_race_cip_mem) {
        GlobalUnlock(g_race_cip_mem);
        GlobalFree(g_race_cip_mem);
        g_race_cip_mem = 0;
        g_race_cip = 0;
    }
    for (p = 0; p < 10; p++) {
        wave_free(g_race_se_move[p]);
    }
}

// FUNCTION 0x404FE1
int race_load_wave(int a1, int a2)
{
    int p[50];
    int a;

    str_printf((int)p, "doz%03d.wav", a1);
    a = wave_load("pcm.pak", (int)p, a2);
    return a;
}

// FUNCTION 0x405033
void race_money_load(void)
{
    HGLOBAL h;
    DWORD  *p;

    g_money = 100;
    if (file_load("namahamu.ini", &h)) {
        p = GlobalLock(h);
        if (*p <= 999999)
            g_money = *p;
        GlobalUnlock(h);
        GlobalFree(h);
    }
}

// FUNCTION 0x40509E
void race_money_save(void)
{
    int i;

    for (i = 0; i < 10; i++)
        g_money += g_bets[i * 2];
    file_save("namahamu.ini", &g_money, 4, 1);
}
