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
extern int ctx_view_load_0,ctx_view_load_1;
// FUNCTION 0x410B50
void view_load(BYTE no)
{
    char    name[32];
    DWORD   size;
    HGLOBAL h;
    BYTE   *p;

    if (no != g_view_no || g_view_text == 0) {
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

/* Loads save file `slot` into both kept states.  flags[106..112] of a file are the time it was written;
 * flags[114] must be 0. */
extern int ctx_save_read_0,ctx_save_read_1,ctx_save_read_2,ctx_save_read_3,ctx_save_read_4;
// FUNCTION 0x4048D0
short save_read(short slot)
{
    char    name[64];
    DWORD   size;
    HGLOBAL h;
    BYTE   *p;
    short   i, ok;

    str_format(name, "MAXX_%02d.SAV", slot);
    h = file_load(name, &size);
    p = mem_lock(h);
    ok = 0;
    g_save_valid = 0;
    memset(g_state.flags, 0, 128);
    g_state.log_count = 0;
    g_state.effect_no = 0;
    g_state.a176 = 0;
    g_state.cd_no = 0xFF;
    if (size == 4206) {
        /* Never true, and leaves no code; but without a second test here the compiler still knows that ok is 0
         * and shares its register with i.  To Heart has this test, with this body, in place of the outer one. */
        if (size != 4206) {
            handle_free(&h);
            return 0;
        }
        if (save_decode(p) && ((State *)p)->flags[114] == 0) {
            for (i = 0; i < 4206u; i++) {
                g_save_a[i] = *(p + i);
                g_save_b[i] = g_save_a[i];
            }
            ok = 1;
        }
        handle_free(&h);
        return ok;
    }
}

// FUNCTION 0x4049B0
void save_write(short slot)
{
    char       name[64];
    SYSTEMTIME tm;
    HGLOBAL    h;
    BYTE      *p;
    short      i;

    h = mem_alloc(4206 + 15, "save tmp");
    p = mem_lock(h);
    for (i = 0; i < 4206u; i++)
        *(p + i) = g_save_b[i];
    GetLocalTime(&tm);
    ((State *)p)->flags[106] = (BYTE)tm.wYear;
    ((State *)p)->flags[107] = tm.wYear >> 8;
    ((State *)p)->flags[108] = (BYTE)tm.wMonth;
    ((State *)p)->flags[109] = (BYTE)tm.wDay;
    ((State *)p)->flags[110] = (BYTE)tm.wHour;
    ((State *)p)->flags[111] = (BYTE)tm.wMinute;
    ((State *)p)->flags[112] = (BYTE)tm.wSecond;
    save_encode(p);
    str_format(name, "MAXX_%02d.SAV", slot);
    file_save(name, p, 4206);
    handle_free(&h);
}
