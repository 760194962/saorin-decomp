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

/* Plays the track of tune n once, up to 2 seconds and 37 frames before its end; cd_poll() starts it again unless n is 0 */
// FUNCTION 0x40AC30
void cd_play(BYTE n)
{
    MCI_SEEK_PARMS seek;
    MCI_STATUS_PARMS st;
    MCI_PLAY_PARMS p;
    MCI_SET_PARMS set;
    BYTE track;
    BYTE from;
    BYTE min;
    BYTE sec;
    BYTE frame;


    if (n == 0xFF)
        return;
    if (n == g_state.cd_no && g_cd_mode == 1)
        return;
    if (!g_music_on) {
        g_cd_loop = 1;
        g_state.cd_no = n;
        g_cd_mode = 1;
        return;
    }
    if (g_cd_state == 0)
        cd_open(1);
    if (g_cd_state != 4) {
        g_cd_loop = 1;
        g_state.cd_no = n;
        g_cd_mode = 1;
        return;
    }
    if (g_cd_mode == 1)
        cd_stop();
    g_state.cd_no = n;
    track = g_cd_tracks[n] + 1;
    set.dwCallback = (DWORD)g_hwnd;
    set.dwTimeFormat = MCI_FORMAT_TMSF;
    mciSendCommand(g_cd_dev, MCI_SET, MCI_SET_TIME_FORMAT, (DWORD)&set);
    set.dwCallback = (DWORD)g_hwnd;     /* meant for seek, which goes without */
    seek.dwTo = track + 1;
    mciSendCommand(g_cd_dev, MCI_SEEK, MCI_TO, (DWORD)&seek);
    set.dwCallback = (DWORD)g_hwnd;
    set.dwTimeFormat = MCI_FORMAT_MSF;
    mciSendCommand(g_cd_dev, MCI_SET, MCI_SET_TIME_FORMAT, (DWORD)&set);
    st.dwTrack = track + 1;
    st.dwItem = MCI_STATUS_LENGTH;
    mciSendCommand(g_cd_dev, MCI_STATUS, MCI_STATUS_ITEM | MCI_TRACK, (DWORD)&st);
    from = track + 1;
    min = MCI_MSF_MINUTE(st.dwReturn);
    sec = MCI_MSF_SECOND(st.dwReturn);
    frame = MCI_MSF_FRAME(st.dwReturn);
    if (sec >= 2) {
        sec -= 2;
    } else if (min) {
        sec += 58;
        min--;
    }
    if (frame >= 37) {
        frame -= 37;
    } else if (sec) {
        sec--;
        frame += 37;
    } else if (min) {
        sec += 59;
        min--;
        frame += 37;
    }
    set.dwCallback = (DWORD)g_hwnd;
    set.dwTimeFormat = MCI_FORMAT_TMSF;
    mciSendCommand(g_cd_dev, MCI_SET, MCI_SET_TIME_FORMAT, (DWORD)&set);
    p.dwCallback = (DWORD)g_hwnd;
    p.dwFrom = from;
    p.dwTo = (((frame << 16) | min) << 8) | (sec << 16) | from;
    if (!mciSendCommand(g_cd_dev, MCI_PLAY, MCI_NOTIFY | MCI_FROM | MCI_TO, (DWORD)&p))
        g_cd_mode = 1;
    g_cd_wait = 10;
    if (n == 0)
        g_cd_loop = 0;
    else
        g_cd_loop = 1;
}
