#include "match.h"
#include "state.h"

extern int     g_cd_state, g_cd_mode;
extern MCIDEVICEID g_cd_dev;
extern WORD    g_cd_loop, g_se_on;
extern HGLOBAL g_se_data;
extern DWORD   g_se_size;

void cd_play(BYTE n);
void cd_stop(void);
void se_stop(void);

extern HWAVEOUT g_wave;
extern WAVEHDR  g_wave_hdr;
void    mem_unwire(HGLOBAL h);
void    chr_free(BYTE n);
void    str_format(char *out, char *fmt, ...);
HGLOBAL pak_load(char *name, DWORD *size);

// FUNCTION 0x40AEB0
void cd_play_once(BYTE n)
{
    cd_play(n);
    g_cd_loop = 0;
}

// FUNCTION 0x40AF50
void cd_pause_mark(void)
{
    g_cd_mode = 2;
}

// FUNCTION 0x40B240
void se_stop(void)
{
    if (g_state.se_playing) {
        if (g_se_on == 1) {
            waveOutReset(g_wave);
            waveOutUnprepareHeader(g_wave, &g_wave_hdr, sizeof g_wave_hdr);
            waveOutClose(g_wave);
            mem_unwire(g_se_data);
        }
        g_state.se_playing = 0;
    }
}

// FUNCTION 0x40B310
void se_free(void)
{
    if (g_state.se_playing)
        se_stop();
    if (g_se_data) {
        handle_free(&g_se_data);
        g_se_size = 0;
    }
    g_state.se_playing = 0;
    g_state.se_no = 0xFF;
}

