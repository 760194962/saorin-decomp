#include <windows.h>

int file_load();
int pak_load();
int pal_apply();
int pal_load();
int sprite_free();
int sprite_init();
int str_printf();
int wave_free();
int wave_load();
int menu_load_wave(int a1, int a2);

extern int g_menu_back_mem;
extern int g_menu_back_map;
extern int g_menu_cip_mem;
extern int g_menu_spr;
extern int g_manual_cip;
extern int g_manual_back_map;
extern int g_menu_spr_mem;
extern int g_menu_cip;
extern int g_ex_spr_mem;
extern int g_manual_cip_mem;
extern int g_manual_back_mem;
extern int g_menu_back_cip_mem;
extern int g_menu_back_cip;
extern int g_menu_color;
extern int g_menu_se_move[];
extern int g_menu_se_ok;
extern int g_menu_se_cancel;

// FUNCTION 0x41B590
int menu_data_init(void)
{
    int p;

    g_menu_back_mem = 0;
    g_menu_back_map = 0;
    g_menu_back_cip_mem = 0;
    g_menu_back_cip = 0;
    g_menu_spr_mem = 0;
    g_menu_spr = 0;
    g_menu_cip_mem = 0;
    g_menu_cip = 0;
    g_manual_back_mem = 0;
    g_manual_back_map = 0;
    g_manual_cip_mem = 0;
    g_manual_cip = 0;
    for (p = 0; p < 5; p++) {
        sprite_init(p * 16 + (int)&g_ex_spr_mem);
    }
}

// FUNCTION 0x41B648
int menu_data_load(void)
{
    if (pak_load("saorin01.pak", "saoback.mpi", 1, (int)&g_menu_back_mem)) {
        g_menu_back_map = GlobalLock(g_menu_back_mem);
    }
    if (pak_load("saorin01.pak", "saoback.cip", 1, (int)&g_menu_back_cip_mem)) {
        g_menu_back_cip = GlobalLock(g_menu_back_cip_mem);
    }
    switch (g_menu_color) {
    case 0:
        pal_load("saorin01.pak", "saoback.c16");
        break;
    case 1:
        pal_load("saorin01.pak", "saoback2.c16");
        break;
    case 2:
        pal_load("saorin01.pak", "saoback3.c16");
        break;
    case 3:
        pal_load("saorin01.pak", "saoback4.c16");
        break;
    default:
        pal_load("saorin01.pak", "saoback.c16");
        break;
        break;
    }
    if (pak_load("saorin01.pak", "saomenu.spr", 1, (int)&g_menu_spr_mem)) {
        g_menu_spr = GlobalLock(g_menu_spr_mem);
    }
    if (pak_load("saorin01.pak", "saomenu.cip", 1, (int)&g_menu_cip_mem)) {
        g_menu_cip = GlobalLock(g_menu_cip_mem);
    }
    pal_load("saorin01.pak", "saomenu.c16");
    pal_load("saorin01.pak", "saosys.c16");
    pal_apply();
    g_menu_se_move[0] = menu_load_wave(6, 1);
    g_menu_se_ok = menu_load_wave(7, 1);
    g_menu_se_cancel = menu_load_wave(11, 1);
}

// FUNCTION 0x41B823
int menu_data_free(void)
{
    int p;

    if (g_menu_back_mem) {
        GlobalUnlock(g_menu_back_mem);
        GlobalFree(g_menu_back_mem);
        g_menu_back_mem = 0;
        g_menu_back_map = 0;
    }
    if (g_menu_back_cip_mem) {
        GlobalUnlock(g_menu_back_cip_mem);
        GlobalFree(g_menu_back_cip_mem);
        g_menu_back_cip_mem = 0;
        g_menu_back_cip = 0;
    }
    if (g_menu_spr_mem) {
        GlobalUnlock(g_menu_spr_mem);
        GlobalFree(g_menu_spr_mem);
        g_menu_spr_mem = 0;
        g_menu_spr = 0;
    }
    if (g_menu_cip_mem) {
        GlobalUnlock(g_menu_cip_mem);
        GlobalFree(g_menu_cip_mem);
        g_menu_cip_mem = 0;
        g_menu_cip = 0;
    }
    for (p = 0; p < 5; p++) {
        sprite_free(p * 16 + (int)&g_ex_spr_mem);
    }
    for (p = 0; p < 10; p++) {
        wave_free(g_menu_se_move[p]);
    }
}

// FUNCTION 0x41B978
int menu_set_color(int a1)
{
    g_menu_color = a1;
    switch (g_menu_color) {
    case 0:
        pal_load("saorin01.pak", "saoback.c16");
        break;
    case 1:
        pal_load("saorin01.pak", "saoback2.c16");
        break;
    case 2:
        pal_load("saorin01.pak", "saoback3.c16");
        break;
    case 3:
        pal_load("saorin01.pak", "saoback4.c16");
        break;
    case 4:
        pal_load("saorin01.pak", "saoback5.c16");
        break;
    case 5:
        pal_load("saorin01.pak", "saoback6.c16");
        break;
    case 6:
        pal_load("saorin01.pak", "saoback7.c16");
        break;
    case 7:
        pal_load("saorin01.pak", "saoback8.c16");
        break;
    case 8:
        pal_load("saorin01.pak", "saoback9.c16");
        break;
    case 9:
        pal_load("saorin01.pak", "saobacka.c16");
        break;
    default:
        pal_load("saorin01.pak", "saoback.c16");
        break;
        break;
    }
    pal_apply();
}

// FUNCTION 0x41BADE
int menu_load_wave(int a1, int a2)
{
    int p[25];
    int a;

    str_printf((int)p, "doz%03d.wav", a1);
    a = wave_load("pcm.pak", (int)p, a2);
    return a;
}

// FUNCTION 0x41BB21
int menu_ini_load(void)
{
    int p;
    int a;

    if (file_load("saorin.ini", (int)&a)) {
        p = GlobalLock(a);
        GlobalUnlock(a);
        GlobalFree(a);
    }
}

// FUNCTION 0x41BB69
int menu_ini_save(void)
{
}
