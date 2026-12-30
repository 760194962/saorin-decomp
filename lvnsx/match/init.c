#include "match.h"

extern char   *g_ini_file, *g_ini_section, *g_ini_key;
extern char    g_game_dir[256];
extern HGLOBAL g_knj, g_bg_image[1], g_chr_image[8], g_scn_event, g_scn_text, g_se_data, g_mem_41C848;

void    cd_open(int quiet);
void    cd_close(void);
int     font_load(void);
void    font_free(void);
HGLOBAL pak_load(char *name, DWORD *size);
void    ini_read(void);

// FUNCTION 0x40B860
int game_init(void)
{
    DWORD size;

    GetCurrentDirectory(256, g_game_dir);
    cd_open(0);
    if (!font_load())
        return 0;
    g_knj = pak_load("KNJ_ALL.KNJ", &size);
    if (!g_knj)
        return 0;
    SetTimer(g_hwnd, 1, 60, 0);
    ini_read();
    return 1;
}

// FUNCTION 0x40B8D0
void game_free(void)
{
    KillTimer(g_hwnd, 1);
    handle_free(&g_knj);
    handle_free(&g_bg_image[0]);
    handle_free(&g_scn_event);
    handle_free(&g_scn_text);
    handle_free(&g_se_data);
    handle_free(&g_mem_41C848);
    font_free();
    cd_close();
}

extern WORD g_music_on, g_se_on, g_skip_on, g_auto_cursor, g_low;

/* The settings start from fixed values: this version keeps no .ini */
// FUNCTION 0x40B820
void ini_read(void)
{
    g_music_on = 1;
    g_se_on = 1;
    g_skip_on = 0;
    g_auto_cursor = 1;
    g_low = 0;
}
