/* Audio: CD music and the sound-effect buffer, mixed with SDL audio.
 *
 * CD music follows LVNS3.EXE's MCI code (0x401230):
 *  - a track is played from its start "to" its MCI length; for a looping
 *    track the end is cut 2 s 37 frames (187 CD frames) early (0x4013AB),
 *    and a poll restarts it once the drive reports "stopped" (0x4011A2);
 *  - the MCI length runs from INDEX 01 to the next track's INDEX 01, so on
 *    a CD image the cut lands in the next track's pregap, as on the drive.
 *    The mp3 rips made for _inmm are padded with ~2.5 s of silence for the
 *    same reason, so the same cut applies to them.
 */
#include "audio.h"
#include "disc.h"
#include <SDL.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define DR_MP3_IMPLEMENTATION
#include "third_party/dr_mp3.h"
#define DR_FLAC_IMPLEMENTATION
#define DR_FLAC_NO_OGG
#include "third_party/dr_flac.h"

#ifdef _WIN32
#define SEEK64(f, o) _fseeki64((f), (long long)(o), SEEK_SET)
#else
#include <sys/types.h>
#define SEEK64(f, o) fseeko((f), (off_t)(o), SEEK_SET)
#endif

#define RATE 44100
#define LOOP_TRIM_FRAMES ((uint64_t)187 * RATE / 75)

static SDL_AudioDeviceID dev;
static int virt;                 /* RC_VCLOCK (win32.c): no device */
static FILE *virt_log;
static char music_dir[1024];
static char ost_dir[1024];             /* the other music CD, if it is there: a cue, or a FLAC or mp3 for each track */
static Disc ost_disc;
static int ost_cue;                    /* it is a cue */
static int ost_in;                     /* it is the one in the drive */
static const Disc *disc;

typedef struct {
    int track;                          /* -1 = none */
    int loop;                           /* restart at the end */
    int cut;                            /* end 187 frames early (played as a loop) */
    int playing;
    int raw;                            /* CD-DA from the image, else mp3 */
    drmp3 mp3;
    drflac *flac;                       /* a track of the other CD, if not mp3 */
    uint64_t fbase;                     /* where it begins in the FLAC */
    FILE *rf;
    uint64_t roff, rstored;             /* byte offset, frames stored in the file */
    uint64_t total, pos, loop_end;
} Src;

static Src mu = { .track = -1 }, nx = { .track = -1 };
static int fade_total, fade_left;       /* frames; 0 = no fade */
static int mu_vol = 256, se_vol = 256;  /* 0..256 (auxSetVolume / waveOutSetVolume) */
static volatile int port_mu = 100, port_se = 100;
static int nx_ready;                    /* start nx when the fade ends */
static int nx_delay;                    /* frames of silence before nx when nothing was playing */

static struct {
    int16_t *pcm;                       /* 22050 Hz mono */
    size_t len;
    int playing, loops_left;            /* -1 endless */
    double pos;                         /* in source samples */
    int fadein_total, fadein_done;      /* frames at 44100 */
    int fade_total, fade_left;
} se;

static void src_close(Src *s) {
    if (s->track >= 0) { if (s->raw) fclose(s->rf); else if (s->flac) drflac_close(s->flac); else drmp3_uninit(&s->mp3); }
    s->track = -1; s->playing = 0;
}

static void src_rewind(Src *s) {
    if (s->raw) SEEK64(s->rf, s->roff); else if (s->flac) drflac_seek_to_pcm_frame(s->flac, s->fbase); else drmp3_seek_to_pcm_frame(&s->mp3, 0);
    s->pos = 0;
}

/* The number a file of the other CD begins with ("Track01.flac", "01 - Opening.flac"), 0 if it is no track. */
static int ost_number(const char *name) {
    const char *dot = strrchr(name, '.');
    int n = 0;
    if (!dot || (strcasecmp(dot, ".flac") != 0 && strcasecmp(dot, ".mp3") != 0)) return 0;
    if (strncasecmp(name, "Track", 5) == 0) name += 5;
    return sscanf(name, "%2d", &n) == 1 && n > 0 ? n : 0;
}

/* Where the samples of a WAV begin and how many bytes they are; 0 = 44.1 kHz, 16 bits, stereo */
static int wav_data(FILE *f, uint32_t *at, uint32_t *size) {
    uint8_t b[24];
    uint32_t p = 12;
    int ok = 0;
    if (fread(b, 1, 12, f) != 12 || memcmp(b, "RIFF", 4) || memcmp(b + 8, "WAVE", 4)) return -1;
    while (SEEK64(f, p) == 0 && fread(b, 1, 8, f) == 8) {
        uint32_t n = b[4] | b[5] << 8 | b[6] << 16 | (uint32_t)b[7] << 24;
        if (!memcmp(b, "data", 4)) { *at = p + 8; *size = n; return ok ? 0 : -1; }
        if (!memcmp(b, "fmt ", 4)) {
            if (n < 16 || fread(b + 8, 1, 16, f) != 16) return -1;
            ok = b[10] == 2 && (b[12] | b[13] << 8 | b[14] << 16) == RATE && b[22] == 16;
        }
        p += 8 + n + (n & 1);
    }
    return -1;
}

/* A track by the cue, in a raw image, a WAV or a FLAC (disc.c counts all of them as raw sectors). */
static int ost_cue_open(Src *s, int track) {
    const DiscTrack *t = NULL, *next = NULL;
    const char *path, *dot;
    uint64_t off, stored, total;
    if (disc_audio(&ost_disc, track, &path, &off, &stored, &total) != 0) return -1;
    for (int i = 0; i < ost_disc.n; i++) if (ost_disc.t[i].num == track) {
        t = &ost_disc.t[i];
        if (i + 1 < ost_disc.n && t[1].file == t->file) next = t + 1;
    }
    dot = strrchr(path, '.');
    if (dot && strcasecmp(dot, ".flac") == 0) {
        if (!(s->flac = drflac_open_file(path, NULL))) return -1;
        s->fbase = off / 4;
        if (s->flac->channels > 2 || s->flac->sampleRate != RATE || s->flac->totalPCMFrameCount <= s->fbase) { drflac_close(s->flac); s->flac = NULL; return -1; }
        s->total = s->flac->totalPCMFrameCount - s->fbase;
    } else {
        FILE *f = fopen(path, "rb");
        if (!f) return -1;
        if (dot && strcasecmp(dot, ".wav") == 0) {
            uint32_t at, size;
            if (wav_data(f, &at, &size) != 0 || size <= off) { fclose(f); return -1; }
            stored = total = (size - off) / 4;
            off += at;
        }
        setvbuf(f, NULL, _IOFBF, 64 * 1024);
        s->raw = 1; s->rf = f; s->roff = off; s->rstored = stored; s->total = total;
    }
    if (next && (s->flac || total == stored) && s->total > (uint64_t)(next->idx1 - t->idx1) * 588)
        s->total = (uint64_t)(next->idx1 - t->idx1) * 588;
    return 0;
}

static uint64_t mp3_total(drmp3 *m, int track);
static int ost_open(Src *s, int track) {
    if (ost_cue) return ost_cue_open(s, track);
    char path[1300] = "";
    DIR *dp = opendir(ost_dir);
    struct dirent *de;
    if (!dp) return -1;
    while (!path[0] && (de = readdir(dp)) != NULL)
        if (ost_number(de->d_name) == track) snprintf(path, sizeof path, "%s/%s", ost_dir, de->d_name);
    closedir(dp);
    if (!path[0]) return -1;
    if (strcasecmp(strrchr(path, '.'), ".flac") == 0) {
        if (!(s->flac = drflac_open_file(path, NULL))) return -1;
        if (s->flac->channels > 2 || s->flac->sampleRate != RATE) { drflac_close(s->flac); s->flac = NULL; return -1; }
        s->total = s->flac->totalPCMFrameCount;
    } else {
        if (!drmp3_init_file(&s->mp3, path, NULL)) return -1;
        s->total = mp3_total(&s->mp3, -1);
    }
    return 0;
}

/* Changes the CD in the drive; without the other one the game's own stays in. */
void audio_other_cd(int on) {
    DIR *dp = on ? opendir(ost_dir) : NULL;
    struct dirent *de;
    if (ost_cue) disc_close(&ost_disc);
    ost_in = ost_cue = 0;
    if (!dp) return;
    if (disc_open_dir(&ost_disc, ost_dir) == 0) ost_in = ost_cue = 1;
    while ((de = readdir(dp)) != NULL) if (ost_number(de->d_name)) ost_in = 1;
    closedir(dp);
}

/* Counting the samples of an mp3 reads all of it, so it is done once for each track of the game's own CD, and not at all when only
 * the number of tracks is wanted. */
static int probing;
static uint64_t mp3_total(drmp3 *m, int track) {
    static uint64_t known[100];
    if (probing) return 1;
    if (track < 0 || track >= 100) return drmp3_get_pcm_frame_count(m);
    if (!known[track]) known[track] = drmp3_get_pcm_frame_count(m);
    return known[track];
}

/* opens a track without touching the audio thread */
static int src_open(Src *s, int track, int loop) {
    memset(s, 0, sizeof *s);
    s->track = -1;
    if (ost_in) {
        if (ost_open(s, track) != 0) return -1;
    } else if (disc) {
        const char *path;
        uint64_t off, stored, total;
        if (disc_audio(disc, track, &path, &off, &stored, &total) != 0) return -1;
        FILE *f = fopen(path, "rb");
        if (!f) return -1;
        setvbuf(f, NULL, _IOFBF, 64 * 1024);
        s->raw = 1; s->rf = f; s->roff = off; s->rstored = stored; s->total = total;
    } else {
        char base[64], path[1300];
        snprintf(base, sizeof base, "Track%02d.mp3", track);
        snprintf(path, sizeof path, "%s/%s", music_dir, base);
        if (!drmp3_init_file(&s->mp3, path, NULL)) {
            int found = 0;
            DIR *dp = opendir(music_dir);
            if (dp) {
                struct dirent *de;
                while ((de = readdir(dp)) != NULL) {
                    int n1 = 0, n2 = 0;      /* also "02 Track 2.mp3" */
                    if (strcasecmp(de->d_name, base) == 0 || (sscanf(de->d_name, "%d Track %d.mp3", &n1, &n2) == 2 && n1 == track && n2 == track)) {
                        snprintf(path, sizeof path, "%s/%s", music_dir, de->d_name);
                        found = drmp3_init_file(&s->mp3, path, NULL) ? 1 : 0;
                        break;
                    }
                }
                closedir(dp);
            }
            if (!found) return -1;
        }
        s->total = mp3_total(&s->mp3, track);
    }
    s->track = track; s->loop = loop; s->cut = loop;
    s->loop_end = s->total > LOOP_TRIM_FRAMES * 2 ? s->total - LOOP_TRIM_FRAMES : s->total;
    src_rewind(s);
    s->playing = 1;
    return 0;
}

/* reads up to `want` frames as stereo; returns frames, 0 at the end */
static int src_read(Src *s, int16_t *buf, int want) {
    uint64_t end = s->cut ? s->loop_end : s->total;
    if (s->pos >= end) return 0;
    if ((uint64_t)want > end - s->pos) want = (int)(end - s->pos);
    int got;
    if (s->raw) {
        if (s->pos < s->rstored) {
            uint64_t n = s->rstored - s->pos;
            if (n < (uint64_t)want) want = (int)n;
            got = (int)fread(buf, 4, want, s->rf);
            if (got <= 0) { memset(buf, 0, (size_t)want * 4); got = want; }
        } else {                        /* pregap not stored in the image */
            memset(buf, 0, (size_t)want * 4); got = want;
        }
    } else {
        static int16_t tmp[4096 * 2];
        int ch = s->flac ? s->flac->channels : s->mp3.channels;
        if (want > 4096 / (ch > 2 ? ch : 2) * 2) want = 4096 / (ch > 2 ? ch : 2) * 2;
        got = s->flac ? (int)drflac_read_pcm_frames_s16(s->flac, want, tmp) : (int)drmp3_read_pcm_frames_s16(&s->mp3, want, tmp);
        if (got <= 0) { s->pos = end; return 0; }
        for (int i = 0; i < got; i++) {
            buf[i * 2]     = tmp[i * ch];
            buf[i * 2 + 1] = ch >= 2 ? tmp[i * ch + 1] : tmp[i * ch];
        }
    }
    s->pos += got;
    return got;
}

static void mix(void *ud, Uint8 *stream, int bytes) {
    (void)ud;
    int16_t *out = (int16_t *)stream;
    int frames = bytes / 4;
    memset(stream, 0, bytes);
    static int16_t buf[4096 * 2];

    /* music */
    int done = 0;
    if (!mu.playing && nx_ready && nx_delay > 0) { nx_delay -= frames; done = frames; }
    while (done < frames) {
        if (!mu.playing) {
            if (nx_ready && !fade_total && nx_delay <= 0) { src_close(&mu); mu = nx; nx.track = -1; nx_ready = 0; continue; }
            break;
        }
        int want = frames - done;
        if (want > 4096) want = 4096;
        int got = src_read(&mu, buf, want);
        if (got == 0) {
            if (mu.loop && !fade_total) { src_rewind(&mu); continue; }
            mu.playing = 0;
            if (fade_total) { fade_total = fade_left = 0; }
            continue;
        }
        for (int i = 0; i < got; i++) {
            int vol = 256;
            if (fade_total) {
                vol = fade_left * 256 / fade_total;
                if (fade_left > 0) fade_left--;
            }
            vol = vol * mu_vol / 256 * port_mu / 100;
            out[(done + i) * 2]     = (int16_t)(buf[i * 2] * vol / 256);
            out[(done + i) * 2 + 1] = (int16_t)(buf[i * 2 + 1] * vol / 256);
        }
        done += got;
        if (fade_total && fade_left <= 0) { mu.playing = 0; fade_total = 0; }
    }
    if (!mu.playing && nx_ready && !fade_total && nx_delay <= 0) { src_close(&mu); mu = nx; nx.track = -1; nx_ready = 0; }

    /* sound effect: 22050 -> 44100, linear interpolation */
    if (se.playing && se.pcm && se.len) {
        for (int i = 0; i < frames && se.playing; i++) {
            size_t k = (size_t)se.pos;
            double f = se.pos - k;
            int a = se.pcm[k], b = k + 1 < se.len ? se.pcm[k + 1] : a;
            int v = (int)(a + (b - a) * f);
            int vol = 256;
            if (se.fadein_total && se.fadein_done < se.fadein_total) vol = se.fadein_done++ * 256 / se.fadein_total;
            if (se.fade_total) { vol = vol * se.fade_left / se.fade_total; if (se.fade_left > 0) se.fade_left--; else { se.playing = 0; break; } }
            v = v * vol / 256 * se_vol / 256 * port_se / 100;
            for (int c = 0; c < 2; c++) {
                int m = out[i * 2 + c] + v;
                out[i * 2 + c] = (int16_t)(m > 32767 ? 32767 : m < -32768 ? -32768 : m);
            }
            se.pos += 0.5;
            if (se.pos >= se.len) {
                se.pos = 0;
                if (se.loops_left > 0 && --se.loops_left == 0) se.playing = 0;
            }
        }
    }
}

void audio_virtual(FILE *log) { virt = 1; virt_log = log; }
/* The sound of the next ms.  Logged: what plays, when it changes, and a hash of all samples so far every second. */
void audio_virtual_advance(int ms, unsigned now) {
    static int16_t out[1024 * 2]; static uint64_t h = 1469598103934665603ull;
    static int was_mu = -1, was_se; static unsigned next;
    int left = ms * RATE / 1000;
    if (!virt) return;
    while (left > 0) {
        int n = left > 1024 ? 1024 : left;
        mix(NULL, (Uint8 *)out, n * 4);
        for (int i = 0; i < n * 2; i++) h = (h ^ (uint16_t)out[i]) * 1099511628211ull;
        left -= n;
    }
    if (!virt_log) return;
    int m = mu.playing ? mu.track : -1, e = se.playing;
    if (m != was_mu) { was_mu = m; fprintf(virt_log, "%u music %d\n", now, m); }
    if (e != was_se) { was_se = e; fprintf(virt_log, "%u se %d\n", now, e); }
    if (now >= next) { next = now + 1000; fprintf(virt_log, "%u pcm %016llx\n", now, (unsigned long long)h); }
}

void audio_use_disc(const Disc *d) { disc = d; }

int audio_init(const char *data_dir) {
    snprintf(music_dir, sizeof music_dir, "%s/music", data_dir);
    snprintf(ost_dir, sizeof ost_dir, "%s/ost", data_dir);
    if (virt) return 0;
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) return -1;
    SDL_AudioSpec want = {0}, have;
    want.freq = RATE; want.format = AUDIO_S16SYS; want.channels = 2; want.samples = 1024; want.callback = mix;
    dev = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
    if (!dev) return -1;
    SDL_PauseAudioDevice(dev, 0);
    return 0;
}

void audio_quit(void) {
    if (dev) SDL_CloseAudioDevice(dev);
    dev = 0;
    src_close(&mu); src_close(&nx); nx_ready = 0;
    free(se.pcm);
}

void audio_music_set_volume(int v) { mu_vol = v < 0 ? 0 : v > 256 ? 256 : v; }
void audio_se_set_volume(int v) { se_vol = v < 0 ? 0 : v > 256 ? 256 : v; }
void audio_port_volume(int music, int se) { port_mu = music; port_se = se; }

/* Length of a track in ms (the recompiled exe asks the "CD" for it), -1 if missing. */
int audio_track_length_ms(int track) {
    static int cache[100];
    if (track < 1 || track >= 100) return -1;
    if (cache[track]) return cache[track];
    Src s;
    if (src_open(&s, track, 0) != 0) return cache[track] = -1;
    int ms = (int)(s.total * 1000 / RATE);
    src_close(&s);
    return cache[track] = ms;
}

/* Whether there is such a track to play */
int audio_has_track(int track) {
    Src s;
    int ok;
    if (track < 1 || track >= 100) return 0;
    probing = 1;
    ok = src_open(&s, track, 0) == 0;
    probing = 0;
    if (ok) { ok = s.total > 0; src_close(&s); }
    return ok;
}

int audio_music_play(int track, int loop) {
    if (!dev && !virt) return -1;
    Src s;
    if (src_open(&s, track, loop) != 0) return -1;
    SDL_LockAudioDevice(dev);
    src_close(&mu); src_close(&nx); nx_ready = 0;
    fade_total = fade_left = 0;
    mu = s;
    SDL_UnlockAudioDevice(dev);
    return 0;
}

int audio_music_fade_then_play(int ms, int track, int loop) {
    if (!dev && !virt) return -1;
    Src s;
    int rc = src_open(&s, track, loop);
    SDL_LockAudioDevice(dev);
    src_close(&nx); nx_ready = 0;
    if (rc == 0) { nx = s; nx_ready = 1; }
    nx_delay = 0;
    if (mu.playing) {
        if (!fade_total) { fade_total = fade_left = ms * RATE / 1000; if (!fade_total) mu.playing = 0; }
    } else nx_delay = ms * RATE / 1000;
    SDL_UnlockAudioDevice(dev);
    return rc;
}

void audio_music_stop(void) {
    if (!dev && !virt) return;
    SDL_LockAudioDevice(dev); src_close(&mu); src_close(&nx); nx_ready = 0; fade_total = fade_left = 0; SDL_UnlockAudioDevice(dev);
}

void audio_music_fadeout(int ms) {
    if (!dev && !virt) return;
    SDL_LockAudioDevice(dev);
    src_close(&nx); nx_ready = 0;
    if (mu.playing && !fade_total) { fade_total = fade_left = ms * RATE / 1000; if (!fade_total) mu.playing = 0; }
    SDL_UnlockAudioDevice(dev);
}

void audio_music_set_loop(int loop) {
    if (!dev && !virt) return;
    SDL_LockAudioDevice(dev);
    if (mu.track >= 0) mu.loop = loop && mu.cut;
    if (loop && mu.track >= 0 && !mu.playing && mu.cut && !nx_ready) { src_rewind(&mu); mu.playing = 1; }
    SDL_UnlockAudioDevice(dev);
}

int audio_music_track(void) {
    int trk;
    if (!dev && !virt) return -1;
    SDL_LockAudioDevice(dev);
    trk = mu.playing ? mu.track : -1;
    SDL_UnlockAudioDevice(dev);
    return trk;
}

int audio_music_remaining_ms(void) {
    int rem = 0;
    if (!dev && !virt) return 0;
    SDL_LockAudioDevice(dev);
    if (!mu.playing) rem = 0;
    else if (mu.loop) rem = -1;
    else {
        uint64_t end = mu.cut ? mu.loop_end : mu.total;
        rem = mu.pos >= end ? 0 : (int)((end - mu.pos) * 1000 / RATE);
    }
    SDL_UnlockAudioDevice(dev);
    return rem;
}

int audio_music_pos_ms(void) {
    int pos = -1;
    if (!dev && !virt) return -1;
    SDL_LockAudioDevice(dev);
    if (mu.playing && mu.track >= 0) {
        pos = (int)((mu.pos * 1000u) / RATE);
    }
    SDL_UnlockAudioDevice(dev);
    return pos;
}

void audio_se_load(const int16_t *pcm, size_t n) {
    if (!dev && !virt) return;
    int16_t *copy = malloc(n * 2 + 2);
    if (!copy) return;
    memcpy(copy, pcm, n * 2);
    SDL_LockAudioDevice(dev);
    free(se.pcm);
    memset(&se, 0, sizeof se);
    se.pcm = copy; se.len = n;
    SDL_UnlockAudioDevice(dev);
}

void audio_se_unload(void) {
    if (!dev && !virt) return;
    SDL_LockAudioDevice(dev); free(se.pcm); memset(&se, 0, sizeof se); SDL_UnlockAudioDevice(dev);
}

void audio_se_play(int loops, int fadein_ms) {
    if (!dev && !virt) return;
    SDL_LockAudioDevice(dev);
    if (se.pcm) {
        se.playing = 1; se.pos = 0; se.loops_left = loops > 0 ? loops : -1;
        se.fadein_total = fadein_ms * RATE / 1000; se.fadein_done = 0;
        se.fade_total = se.fade_left = 0;
    }
    SDL_UnlockAudioDevice(dev);
}

void audio_se_stop(void) {
    if (!dev && !virt) return;
    SDL_LockAudioDevice(dev);
    se.playing = 0; se.fade_total = se.fade_left = 0;
    SDL_UnlockAudioDevice(dev);
}

void audio_se_fadeout(int ms) {
    if (!dev && !virt) return;
    SDL_LockAudioDevice(dev);
    if (se.playing) { se.fade_total = se.fade_left = ms * RATE / 1000; if (!se.fade_total) se.playing = 0; }
    SDL_UnlockAudioDevice(dev);
}

int audio_se_remaining_ms(void) {
    int rem = 0;
    if (!dev && !virt) return 0;
    SDL_LockAudioDevice(dev);
    if (!se.playing) rem = 0;
    else if (se.loops_left < 0) rem = -1;
    else {
        double left = (se.len - se.pos) + (double)(se.loops_left - 1) * se.len;
        rem = (int)(left * 1000 / 22050);
    }
    SDL_UnlockAudioDevice(dev);
    return rem;
}
