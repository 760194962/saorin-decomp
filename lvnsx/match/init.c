#include "match.h"

extern char   *g_ini_file, *g_ini_section, *g_ini_key;
extern char    g_ini_value[256];
extern HGLOBAL g_knj, g_bg_image, g_chr_image[8], g_scn_event, g_scn_text, g_se_data, g_mem_418954;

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

    GetPrivateProfileString(g_ini_section, g_ini_key, 0, g_ini_value, 256, g_ini_file);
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

