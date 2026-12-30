#include "match.h"
#include "state.h"

extern WORD     g_se_on;
extern HGLOBAL  g_se_data;
extern DWORD    g_se_size;
extern HWAVEOUT g_wave;
extern WAVEHDR  g_wave_hdr;
extern WAVEFORMATEX g_wave_fmt;

extern DWORD    g_se_volume;
extern HANDLE   g_se_sem;

void  se_stop(void);
void  wait_ticks(short n);
void  chr_free(BYTE n);
void *mem_wire(HGLOBAL h);

// FUNCTION 0x40B0F0
void se_play(WORD loops, WORD param)
{
    if (g_state.se_no == 0xFF)
        return;
    if (g_state.se_playing)
        se_stop();
    if (g_se_on == 1) {
        g_wave_hdr.lpData = (char *)mem_wire(g_se_data);
        g_wave_hdr.dwBufferLength = g_se_size;
        g_wave_hdr.dwBytesRecorded = g_se_size;
        g_wave_hdr.dwFlags = WHDR_BEGINLOOP | WHDR_ENDLOOP;
        if (loops)
            g_wave_hdr.dwLoops = loops;
        else
            g_wave_hdr.dwLoops = 0xFFFFFFFF;
        g_wave_hdr.lpNext = 0;
        g_wave_hdr.reserved = 0;
        g_wave_fmt.wFormatTag = WAVE_FORMAT_PCM;
        g_wave_fmt.nChannels = 1;
        g_wave_fmt.nSamplesPerSec = 22050;
        g_wave_fmt.nAvgBytesPerSec = 44100;
        g_wave_fmt.nBlockAlign = 2;
        g_wave_fmt.wBitsPerSample = 16;
        g_wave_fmt.cbSize = 0;
        if (waveOutOpen(&g_wave, 0, &g_wave_fmt, (DWORD)g_hwnd, 0, CALLBACK_WINDOW))
            return;
        waveOutPrepareHeader(g_wave, &g_wave_hdr, sizeof(WAVEHDR));
        if (waveOutWrite(g_wave, &g_wave_hdr, sizeof(WAVEHDR))) {
            waveOutUnprepareHeader(g_wave, &g_wave_hdr, sizeof(WAVEHDR));
            waveOutClose(g_wave);
            return;
        }
    }
    g_state.se_playing = 1;
    g_state.se_loops = loops;
    g_state.se_param = param;
}

void    se_free(void);
void    str_format(char *out, char *fmt, ...);
HGLOBAL pak_load(char *name, DWORD *size);

// FUNCTION 0x40B2A0
void se_load(BYTE n)
{
    char name[64];

    if (g_state.se_playing)
        se_stop();
    if (g_state.se_no != 0xFF)
        se_free();
    g_state.se_no = n;
    str_format(name, "KZ_VD%02d.P16", n);
    g_se_data = pak_load(name, &g_se_size);
    g_se_size &= ~1;
}

/* Ends the sound: one that loops for ever is faded out over 32 steps, one that does not is waited for */
// FUNCTION 0x40B370
void se_fade_out(void)
{
    int   i;
    DWORD r, l;

    if (g_se_on == 1 && g_state.se_playing == 1) {
        if (g_skip == 1) {
            se_stop();
            return;
        }
        if (g_state.se_loops == 0) {
            waveOutGetVolume(g_wave, &g_se_volume);
            if (g_se_volume) {
                r = HIWORD(g_se_volume);
                l = LOWORD(g_se_volume);
                for (i = 31; i >= 0; i--) {
                    waveOutSetVolume(g_wave, ((r * i / 32) << 16) + l * i / 32);
                    wait_ticks(5);
                }
            }
            waveOutReset(g_wave);
            waveOutSetVolume(g_wave, g_se_volume);
            se_stop();
        } else {
            ReleaseSemaphore(g_se_sem, 1, 0);
            for (;;) {
                if (g_state.se_playing == 0)
                    break;
                pump_messages();
            }
            WaitForSingleObject(g_se_sem, INFINITE);
        }
    }
}
