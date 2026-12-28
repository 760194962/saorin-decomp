#include <windows.h>
#include <mmsystem.h>

int file_load_ask();
int mem_copy();
int pak_load();
int cd_close(HWND w);
int cd_open(void);
int cd_stop(HWND w);
int wave_close(void);
int wave_find_data(int a1, int a2);
int wave_free(int a1);
int wave_open(void);

extern int g_wave_out;
extern int g_wave_mem[];
extern int g_wave_data[];
extern int g_cd_on;
extern MCIDEVICEID g_cd_dev;
extern int g_wave_on;
extern int g_wave_now;
extern int g_wave_now_data;
extern int g_hwnd;
extern int g_wave_sem;
extern int g_cd_playing;
extern int g_cd_track;
extern int g_cd_pos;
extern int g_wave_playing;
extern int g_wave_priority;
extern int g_wave_busy;
extern int g_wave_hdr_data[];
extern int g_wave_hdr_size[];
extern int g_wave_hdr_recorded[];
extern int g_wave_hdr_user[];
extern int g_wave_hdr_flags[];
extern int g_wave_hdr_loops[];
extern int g_wave_hdr_next[];
extern int g_wave_hdr_reserved[];

// メッセージ
// ＣＤオーディオが使用できないため、音楽は演奏されません。 音楽を演奏する場合は、他のＣＤを使用しているプログラムを 終了してください。
// メッセージ
// ＣＤオーディオが使用できないため、音楽は演奏されません。 音楽を演奏する場合は、他のＣＤを使用しているプログラムを 終了してください。
// FUNCTION 0x405460
int sound_init(int a1)
{
    int p;
    int a;

    g_cd_dev = 0;
    g_wave_out = 0;
    g_cd_on = 1;
    g_wave_on = 1;
    for (a = 0; a < 30; a++) {
        g_wave_mem[a * 10] = 0;
        g_wave_data[a * 10] = 0;
    }
    g_wave_now = 0;
    g_wave_now_data = 0;
    p = cd_open(a1);
    if (p) {
        MessageBoxA(g_hwnd, "\x82" "b\x82" "c\x83I\x81[\x83" "f\x83" "B\x83I\x82\xaa\x8eg\x97p\x82\xc5\x82\xab\x82\xc8\x82\xa2\x82\xbd\x82\xdf\x81" "A\x89\xb9\x8ay\x82\xcd\x89\x89\x91t\x82\xb3\x82\xea\x82\xdc\x82\xb9\x82\xf1\x81" "B\n\x89\xb9\x8ay\x82\xf0\x89\x89\x91t\x82\xb7\x82\xe9\x8f\xea\x8d\x87\x82\xcd\x81" "A\x91\xbc\x82\xcc\x82" "b\x82" "c\x82\xf0\x8eg\x97p\x82\xb5\x82\xc4\x82\xa2\x82\xe9\x83v\x83\x8d\x83O\x83\x89\x83\x80\x82\xf0\n\x8fI\x97\xb9\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81" "B", "\x83\x81\x83" "b\x83Z\x81[\x83W", 0);
    }
    p |= wave_open(a1);
    return p;
}

// FUNCTION 0x405532
int cd_open(void)
{
    int p[3];
    int a;
    int b;
    int c;
    int d[2];
    int e;

    if (g_cd_dev) {
        return -1;
    }
    c = 0;
    p[0] = "cdaudio";
    c = mciSendCommandA(0, 2051, 8192, (int)&b);
    if (!c) {
        g_cd_dev = a;
    }
    if (!c) {
        d[0] = 10;
        c = mciSendCommandA(g_cd_dev, 2061, 1024, (int)&e) | c;
        if (c) {
            mciSendCommandA(g_cd_dev, 2052, 0, 0);
        }
    }
    if (c) {
        g_cd_dev = 0;
    }
    return c;
}

// FUNCTION 0x4055FC
int wave_open(void)
{
    int p;
    short a;
    short b;
    int c;
    int d;
    short e;

    WaitForSingleObject(g_wave_sem, -1);
    p = 0;
    if (!g_wave_out) {
        e = 1;
        *(short *)((char *)&e + 2) = 1;
        d = 11025;
        c = 22050;
        b = 2;
        *(short *)((char *)&b + 2) = 16;
        a = 0;
        p = waveOutOpen((int)&g_wave_out, 0, (int)&e, g_hwnd, 0, 65536);
        if (p) {
            waveOutReset(g_wave_out);
            waveOutClose(g_wave_out);
            g_wave_out = 0;
        }
    }
    ReleaseSemaphore(g_wave_sem, 1, 0);
    return p;
}

// FUNCTION 0x4056BD
int sound_exit(int a1)
{
    int p;
    int a;

    cd_stop(g_hwnd);
    p = cd_close(a1);
    p |= wave_close(a1);
    for (a = 0; a < 30; a++) {
        wave_free(a);
    }
    g_cd_on = 0;
    g_wave_on = 0;
    return p;
}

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

// FUNCTION 0x40579B
int wave_close(void)
{
    int p;

    WaitForSingleObject(g_wave_sem, -1);
    p = 0;
    if (g_wave_out) {
        p = waveOutReset(g_wave_out);
        p = waveOutClose(g_wave_out) | p;
        g_wave_out = 0;
    }
    ReleaseSemaphore(g_wave_sem, 1, 0);
    return p;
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

// FUNCTION 0x40586A
int cd_play(int a1, int a2)
{
    int p;
    int a;
    int b;
    int c;

    g_cd_track = a2;
    g_cd_playing = 1;
    if (!g_cd_on) {
        return 0;
    }
    b = *(unsigned char *)&a2;
    a = (unsigned char)(a2 + 1);
    c = a1;
    p = mciSendCommandA(g_cd_dev, 2054, 13, (int)&c);
    if (p) {
        cd_close(a1);
        cd_open(a1);
        return p;
    }
    return 0;
}

// FUNCTION 0x405902
int cd_check_loop(int a1)
{
    int p;
    int a[2];
    int b;
    int c;

    if (!g_cd_on) {
        return 0;
    }
    if (g_cd_playing == 1) {
        c = a1;
        a[0] = 4;
        p = mciSendCommandA(g_cd_dev, 2068, 257, (int)&c);
        if (p) {
            cd_close(a1);
            cd_open(a1);
            return p;
        }
        if (b == 525) {
            p = cd_play(a1, g_cd_track);
            return p;
        }
    }
    return 0;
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

// FUNCTION 0x405A14
int cd_pause(int a1)
{
    int p;
    int a[2];
    int b;
    int c;
    int d;
    int e;
    int f;

    f = a1;
    if (g_cd_playing == 1) {
        a[0] = 2;
        p = mciSendCommandA(g_cd_dev, 2068, 256, (int)&c);
        if (p) {
            return p;
        }
        g_cd_pos = b;
        g_cd_playing = 2;
        f = a1;
        p = mciSendCommandA(g_cd_dev, 2056, 1, (int)&f);
        if (p) {
            return p;
        }
    } else if (g_cd_playing == 2) {
        if (g_cd_on == 1) {
            e = g_cd_pos;
            d = (g_cd_pos & 255) + 1;
            p = mciSendCommandA(g_cd_dev, 2054, 13, (int)&f);
            if (p) {
                return p;
            }
        }
        g_cd_playing = 1;
    }
    return 0;
}

// FUNCTION 0x405B21
void cd_loop_on(void)
{
    g_cd_on = 1;
}

// FUNCTION 0x405B36
int cd_loop_off(HWND w)
{
    DWORD          err;
    MCI_PLAY_PARMS mci;

    g_cd_on = 0;
    if (g_cd_playing) {
        mci.dwCallback = (DWORD)w;
        err = mciSendCommand(g_cd_dev, MCI_STOP, MCI_NOTIFY, (DWORD)&mci);
        if (err)
            return err;
    }
}

// FUNCTION 0x405B8D
int wave_play(int a1, int a2)
{
    if (a1 < 0 || a1 >= 30) {
        return 1;
    }
    if (!g_wave_on) {
        return 0;
    }
    if (a2 >= g_wave_priority || !g_wave_busy) {
        if (g_wave_now) {
            g_wave_playing = 0;
            g_wave_busy = 0;
            waveOutReset(g_wave_out);
            waveOutUnprepareHeader(g_wave_out, (int)&g_wave_now + 8, 32);
            g_wave_now = 0;
            g_wave_now_data = 0;
        }
        mem_copy((int)&g_wave_now, (int)g_wave_mem + a1 * 40, 40);
        if (waveOutPrepareHeader(g_wave_out, (int)&g_wave_now + 8, 32)) {
            wave_close(g_hwnd);
            wave_open(g_hwnd);
            waveOutPrepareHeader(g_wave_out, (int)&g_wave_now + 8, 32);
        }
        waveOutWrite(g_wave_out, (int)&g_wave_now + 8, 32);
        g_wave_playing = 1;
        g_wave_busy = 1;
        g_wave_priority = a2;
        return;
    }
    return 1;
}

// FUNCTION 0x405CEE
int wave_load_file(int a1, int a2)
{
    int p;
    int a;
    int b;
    int c;
    int d;

    for (c = 0; c < 30; c++) {
        if (!g_wave_mem[c * 10]) {
            b = file_load_ask(a1, (int)g_wave_mem + c * 40);
            p = GlobalLock(g_wave_mem[c * 10]);
            d = wave_find_data(p, (int)&a);
            if (d) {
                b = d;
            }
            g_wave_data[c * 10] = a;
            g_wave_hdr_data[c * 10] = g_wave_data[c * 10];
            g_wave_hdr_size[c * 10] = b;
            g_wave_hdr_recorded[c * 10] = b;
            g_wave_hdr_user[c * 10] = 0;
            g_wave_hdr_flags[c * 10] = 12;
            g_wave_hdr_next[c * 10] = 0;
            g_wave_hdr_reserved[c * 10] = 0;
            if (!a2) {
                g_wave_hdr_loops[c * 10] = -1;
            } else {
                g_wave_hdr_loops[c * 10] = a2;
            }
            return c;
        }
    }
    return -1;
}

// FUNCTION 0x405E55
int wave_load(int a1, int a2, int a3)
{
    int p;
    int a;
    int b;
    int c;
    int d;

    for (c = 0; c < 30; c++) {
        if (!g_wave_mem[c * 10]) {
            b = pak_load(a1, a2, 1, (int)g_wave_mem + c * 40);
            if (g_wave_mem[c * 10]) {
                p = GlobalLock(g_wave_mem[c * 10]);
                d = wave_find_data(p, (int)&a);
                if (d) {
                    b = d;
                }
                g_wave_data[c * 10] = a;
                g_wave_hdr_data[c * 10] = g_wave_data[c * 10];
                g_wave_hdr_size[c * 10] = b;
                g_wave_hdr_recorded[c * 10] = b;
                g_wave_hdr_user[c * 10] = 0;
                g_wave_hdr_flags[c * 10] = 12;
                g_wave_hdr_next[c * 10] = 0;
                g_wave_hdr_reserved[c * 10] = 0;
                if (!a3) {
                    g_wave_hdr_loops[c * 10] = -1;
                } else {
                    g_wave_hdr_loops[c * 10] = a3;
                }
            }
            return c;
        }
    }
    return -1;
}

// FUNCTION 0x405FD6
int wave_free(int a1)
{
    if (a1 < 0 || a1 >= 30) {
        return;
    }
    if (g_wave_mem[a1 * 10]) {
        if (g_wave_mem[a1 * 10] == g_wave_now) {
            g_wave_playing = 0;
            g_wave_busy = 0;
            waveOutReset(g_wave_out);
            waveOutUnprepareHeader(g_wave_out, (int)&g_wave_now + 8, 32);
            g_wave_now = 0;
            g_wave_now_data = 0;
        }
        GlobalUnlock(g_wave_mem[a1 * 10]);
        GlobalFree(g_wave_mem[a1 * 10]);
        g_wave_mem[a1 * 10] = 0;
        g_wave_data[a1 * 10] = 0;
    }
}

// FUNCTION 0x4060BC
int wave_stop(void)
{
    if (g_wave_now_data && g_wave_playing) {
        g_wave_playing = 0;
        g_wave_busy = 0;
        waveOutReset(g_wave_out);
        waveOutUnprepareHeader(g_wave_out, (int)&g_wave_now + 8, 32);
        g_wave_now = 0;
        g_wave_now_data = 0;
    }
}

// FUNCTION 0x40612C
int wave_pause(void)
{
    if (g_wave_now_data) {
        if (g_wave_playing == 1) {
            waveOutPause(g_wave_out);
            g_wave_playing = 2;
            return;
        }
        if (g_wave_playing == 2 && g_wave_on == 1) {
            waveOutRestart(g_wave_out);
            g_wave_playing = 1;
        }
    }
}

// FUNCTION 0x40619C
void wave_on(void)
{
    g_wave_on = 1;
}

// FUNCTION 0x4061B1
void wave_off(void)
{
    g_wave_on = 0;
    wave_stop();
}

// FUNCTION 0x4061CB
int wave_find_data(int a1, int a2)
{
    int p;
    int b;
    int d;
    int e;
    int a;
    int c;
    int f;
    int g;

    e = a1;
    if (!a1) {
        *(int *)a2 = a1;
        return 0;
    }
    p = *(int *)e;
    e += 4;
    c = *(int *)e;
    e += 4;
    d = *(int *)e;
    e += 4;
    if (p != 0x46464952) {
        *(int *)a2 = a1;
        return 0;
    }
    if (d != 0x45564157) {
        *(int *)a2 = a1;
        return 0;
    }
    a = c + e - 4;
    b = 0;
    f = 0;
    g = 0;
    while ((unsigned)a > e) {
        d = *(int *)e;
        e += 4;
        c = *(int *)e;
        e += 4;
        switch (d) {
        case 0x20746d66:
            if (!b && (unsigned)c >= 14) {
                b = e;
            }
            break;
        case 0x61746164:
            if (!f && !g) {
                f = e;
                g = c;
            }
            break;
        }
        if (f && (g && b)) {
            *(int *)a2 = f;
            return g;
        }
        e += c + 1 & ~1;
    }
    *(int *)a2 = a1;
    return 0;
}
