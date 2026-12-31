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

// FUNCTION 0x40A9E0
void cd_open(int quiet)
{
    MCI_OPEN_PARMS op;
    MCI_SET_PARMS  set;
    char           buf[256];
    DWORD          err;
    UINT           n;

    n = auxGetNumDevs();
    if (!quiet)
        g_state.cd_no = 0xFF;
    if (n == 0) {                       /* no sound device at all */
        g_cd_loop = 0;
        g_cd_state = 0;
        g_cd_mode = 0;
        g_cd_dev = 0;
        return;
    }
    g_cd_state = 4;
    g_cd_mode = 0;
    op.lpstrDeviceType = "cdaudio";
    g_cd_loop = 1;
    op.dwCallback = (DWORD)g_hwnd;
    err = mciSendCommand(0, MCI_OPEN, MCI_OPEN_TYPE | MCI_NOTIFY, (DWORD)&op);
    if (err) {
        g_cd_dev = 0;
        g_cd_state = 0;
        if (!quiet) {
            if (err == 265 || err == 291)
                str_format(buf, "%s%s", g_str_cd_err, g_str_cd_busy);
            else
                str_format(buf, g_str_cd_err);
            MessageBox(g_hwnd, buf, "\203f\203o\203C\203X\202\252\203I\201[\203v\203\223\202\305\202\253\202\334\202\271\202\361\201B", MB_ICONHAND);  /* デバイスがオープンできません。 */
        }
        return;
    }
    g_cd_dev = op.wDeviceID;
    if (g_cd_state == 4) {
        set.dwTimeFormat = MCI_FORMAT_TMSF;
        set.dwCallback = (DWORD)g_hwnd;
        mciSendCommand(g_cd_dev, MCI_SET, MCI_SET_TIME_FORMAT, (DWORD)&set);
    }
}

// FUNCTION 0x40AB90
void cd_poll(void)
{
    MCI_STATUS_PARMS st;
    BYTE             n;

    if (g_music_on && g_cd_state == 4 && g_state.cd_no != 0xFF && g_cd_loop == 1 && g_cd_mode == 1
        && g_cd_wait == 0) {
        st.dwItem = MCI_STATUS_MODE;
        st.dwCallback = (DWORD)g_hwnd;
        mciSendCommand(g_cd_dev, MCI_STATUS, MCI_STATUS_ITEM, (DWORD)&st);
        if (st.dwReturn == MCI_MODE_STOP) {
            n = g_state.cd_no;
            cd_stop();
            cd_play(n);
        }
        g_cd_wait = 10;
    }
}

/* Stops the music, turning the volume down in 32 steps first where the sound card can */
// FUNCTION 0x40B050
void cd_wait_end(void)
{
    MCI_STATUS_PARMS st;

    if (g_cd_mode != 1)
        return;
    if (g_cd_state == 4 && g_music_on == 1 && g_state.cd_no != 0xFF && g_cd_loop == 0) {
        for (;;) {
            st.dwCallback = (DWORD)g_hwnd;
            st.dwItem = MCI_STATUS_MODE;
            mciSendCommand(g_cd_dev, MCI_STATUS, MCI_STATUS_ITEM, (DWORD)&st);
            if (st.dwReturn == MCI_MODE_STOP)
                break;
            wait_ticks(60);
        }
    }
    cd_stop();
}
