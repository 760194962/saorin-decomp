#include <windows.h>
#include <mmsystem.h>

// SYMBOL 0x45627C g_cd_dev
// SYMBOL 0x43C4E8 g_cd_playing
// SYMBOL 0x456278 g_cd_loop
// SYMBOL 0x456280 g_music_on
// SYMBOL 0x4060BC cd_restart

extern MCIDEVICEID g_cd_dev;
extern int g_cd_playing, g_cd_loop, g_music_on;

void cd_restart(void);

// FUNCTION 0x40573D
int cd_close(HWND w)
{
    DWORD          err;
    MCI_PLAY_PARMS mci;

    if (g_cd_dev == 0)
        return -1;
    err = 0;
    mci.dwCallback = (DWORD)w;
    err = mciSendCommand(g_cd_dev, MCI_CLOSE, MCI_NOTIFY, (DWORD)&mci);
    g_cd_dev = 0;
    return err;
}

// FUNCTION 0x40580E
void cd_door_open(HWND w)
{
    MCI_SET_PARMS p;

    p.dwCallback = (DWORD)w;
    mciSendCommand(g_cd_dev, MCI_SET, MCI_NOTIFY | MCI_SET_DOOR_OPEN, (DWORD)&p);
}

// FUNCTION 0x40583C
void cd_door_close(HWND w)
{
    MCI_SET_PARMS p;

    p.dwCallback = (DWORD)w;
    mciSendCommand(g_cd_dev, MCI_SET, MCI_NOTIFY | MCI_SET_DOOR_CLOSED, (DWORD)&p);
}

// FUNCTION 0x4059B6
int cd_stop(HWND w)
{
    DWORD          err;
    MCI_PLAY_PARMS mci;

    if (g_cd_playing) {
        g_cd_playing = 0;
        mci.dwCallback = (DWORD)w;
        err = mciSendCommand(g_cd_dev, MCI_STOP, MCI_NOTIFY, (DWORD)&mci);
        if (err)
            return err;
    }
    return 0;
}

// FUNCTION 0x405B21
void cd_loop_on(void)
{
    g_cd_loop = 1;
}

// FUNCTION 0x405B36
int cd_loop_off(HWND w)
{
    DWORD          err;
    MCI_PLAY_PARMS mci;

    g_cd_loop = 0;
    if (g_cd_playing) {
        mci.dwCallback = (DWORD)w;
        err = mciSendCommand(g_cd_dev, MCI_STOP, MCI_NOTIFY, (DWORD)&mci);
        if (err)
            return err;
    }
}

// FUNCTION 0x40619C
void music_on(void)
{
    g_music_on = 1;
}

// FUNCTION 0x4061B1
void music_off(void)
{
    g_music_on = 0;
    cd_restart();
}
