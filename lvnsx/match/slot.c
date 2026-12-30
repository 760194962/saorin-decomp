/* Save files, sizuku.ini, scenario text for the viewer, second start */
#include "match.h"
#include "state.h"

extern BYTE   *g_save_a, *g_save_b;
extern State   g_kept;
extern BYTE    g_save_valid, g_view_no;
extern HGLOBAL g_view_text;
extern char   *g_win_title;
extern WORD    g_win_same, g_win_count, g_win_found;
extern HWND    g_win_other;
extern char   *g_ini_file, *g_ini_section, *g_ini_music, *g_ini_pcm, *g_ini_skip, *g_ini_low, *g_ini_on, *g_ini_off;
extern WORD    g_music_on, g_se_on, g_skip_on, g_low;

void    str_format(char *out, char *fmt, ...);
HGLOBAL file_load(char *name, DWORD *size);
int     file_save(char *name, void *p, DWORD size);
void    save_encode(void *s);
short   save_decode(void *s);
HGLOBAL mem_alloc(DWORD size, char *tag);
int     mem_free(HGLOBAL h);
void    mem_unwire(HGLOBAL h);
HGLOBAL pak_load(char *name, DWORD *size);
HGLOBAL lzss_decode_alloc(void *p, char *tag);
int     str_same(char *a, char *b, int exact);

extern int ctx_view_load_0;
// FUNCTION 0x410B50
void view_load(BYTE no)
{
    char    name[32];
    DWORD   size;
    HGLOBAL h;
    BYTE   *p;

    if (g_view_no != no || g_view_text == 0) {
        if (g_view_text) {
            mem_unwire(g_view_text);
            mem_free(g_view_text);
            g_view_text = 0;
        }
        str_format(name, "%03d.SCN", no);
        h = pak_load(name, &size);
        p = mem_lock(h);
        g_view_text = lzss_decode_alloc(p + (((WORD *)p)[1] << 4), "VIEW MES DATA");
        mem_unlock(h);
        mem_free(h);
        g_view_no = no;
    }
}

