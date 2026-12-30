#include "match3.h"
#include <mmsystem.h>
extern MCIDEVICEID g_cd_dev;
extern BYTE g_cd_previous;
extern HWND g_hwnd;
extern WORD g_cd_holdoff;
extern char g_str_cd_title[];
extern char *g_str_cd_err;
extern DWORD g_se_size;
extern BYTE g_music_to_track[];
extern volatile HWAVEOUT g_waveout;
extern DWORD g_se_saved_vol;
extern DWORD g_op21_clock;
extern WORD g_auto_skip;
extern WAVEFORMATEX g_se_wavefmt;
extern WAVEHDR g_se_wavehdr;
extern int g_cd_mode;
extern WORD g_cd_loop;
extern BYTE g_se_done;
extern HGLOBAL g_se_buf;
extern int g_cd_state;
#include "state.h"

extern WORD g_music_on;
extern WORD g_can_skip;
extern char *g_str_cd_busy;
extern WORD g_se_enabled;

int     str_format(char *buf, char *fmt, ...);
void    wait_ticks(short n);
void    input_clear(void);
void   *mem_wire(HGLOBAL h);
void    mem_unwire(HGLOBAL h);
HGLOBAL pak_load(char *name, DWORD *size, int which);

void cd_play(BYTE n, int loop);
void cd_stop(void);
void se_stop(void);
void se_unload(void);
void se_wave_close(void);

// FUNCTION 0x40AB40
void cd_close(void)
{
    MCI_GENERIC_PARMS gp;

    if (g_cd_state == 4) {
        gp.dwCallback = (DWORD)g_hwnd;
        mciSendCommand(g_cd_dev, MCI_STOP, MCI_NOTIFY, (DWORD)&gp);
        mciSendCommand(g_cd_dev, MCI_CLOSE, MCI_NOTIFY, (DWORD)&gp);
    }
}

// FUNCTION 0x40AED0
void cd_stop(void)
{
    MCI_GENERIC_PARMS gp;

    if (g_cd_mode) {
        if (g_cd_state == 4 && g_music_on) {
            gp.dwCallback = (DWORD)g_hwnd;
            mciSendCommand(g_cd_dev, MCI_STOP, MCI_NOTIFY, (DWORD)&gp);
            g_cd_mode = 0;
            g_cd_previous = g_state.cd_no;
            g_state.cd_no = 0xFF;
        } else {
            g_cd_mode = 0;
            g_cd_previous = g_state.cd_no;
            g_state.cd_no = 0xFF;
        }
    }
}

CTX(0, 3, cd_fade_out)

