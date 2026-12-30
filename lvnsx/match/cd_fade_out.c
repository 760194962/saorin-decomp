#include "match.h"
#include "state.h"

extern int   g_cd_mode, g_cd_state;
extern MCIDEVICEID g_cd_dev;
extern WORD  g_cd_loop, g_music_on, g_cd_wait;
extern BYTE  g_cd_tracks[];
extern char *g_str_cd_err, *g_str_cd_busy;
void cd_play(BYTE n);
void cd_stop(void);
void cd_open(int quiet);
void wait_ticks(short n);
void str_format(char *out, char *fmt, ...);

// FUNCTION 0x40AF60
void cd_fade_out(void)
{
    extern int q_1;
    AUXCAPS caps;
    int i;
    DWORD vol;
    extern int q_3,q_2;
    DWORD r;
    extern int q_5,q_4;
    DWORD l;

    if (g_cd_mode == 0)
        return;
    if (g_cd_state == 4 && g_music_on && g_state.cd_no != 0xFF) {
        auxGetDevCaps(0, &caps, sizeof(caps));
        if (caps.dwSupport & AUXCAPS_VOLUME) {
            if (caps.dwSupport & AUXCAPS_LRVOLUME) {
                auxGetVolume(0, &vol);
                r = HIWORD(vol);
                l = LOWORD(vol);
                for (i = 31; i >= 0; i--) {
                    auxSetVolume(0, ((r * i / 32) << 16) + l * i / 32);
                    wait_ticks(5);
                }
                cd_stop();
                auxSetVolume(0, vol);
            } else {
                cd_stop();
            }
        } else {
            cd_stop();
        }
    } else {
        cd_stop();
    }
}
