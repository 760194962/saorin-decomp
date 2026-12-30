#include "match.h"
#include "state.h"

extern WORD     g_se_on;
extern HGLOBAL  g_se_data;
extern DWORD    g_se_size;
extern HWAVEOUT g_wave;
extern WAVEHDR  g_wave_hdr;
extern WAVEFORMATEX g_wave_fmt;

void  se_stop(void);
void  chr_free(BYTE n);
void *mem_wire(HGLOBAL h);

// FUNCTION 0x40B0F0
void se_play(WORD loops, WORD param)
{
    if (g_state.se_no == 0xFF)
        return;
    if (g_state.se_playing == 1)
        se_stop();
    if (g_se_on == 1) {
        chr_free(0xFF);
        g_wave_hdr.lpData = (char *)mem_wire(g_se_data) + 0x40;
        g_wave_hdr.dwBufferLength = g_se_size - 0x80;
        g_wave_hdr.dwBytesRecorded = g_se_size - 0x80;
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
