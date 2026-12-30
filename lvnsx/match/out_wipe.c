#include "match.h"
#include "state.h"
#include <string.h>

void  present_all(RECT *r);
DWORD tick_now(void);
void  wait_since(DWORD t, short n);
WORD  random_byte(WORD mode);
void  screen_clear_front(HGLOBAL h), buffer_clear(HGLOBAL h);

/* The picture slides off the screen and leaves colour 16 behind: downwards, to the right, upwards or to the left */
// FUNCTION 0x410290
void out_wipe(short dir)
{
    int   i;
    DWORD len, t, off;
    BYTE *src, *dst;

    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    switch (dir) {
    case 0:
        for (i = 0; i < 24; i++) {
            t = tick_now();
            len = (24 - i) * 10240;
            off = 245760 - len;
            len >>= 2;
            __asm {
                pushfd
                pushad
                cld
                mov edi, dst
                add edi, off
                mov esi, src
                mov ecx, 2560
                mov eax, 0x10101010
                rep stosd
                mov ecx, len
                rep movsd
                popad
                popfd
            }
            wait_since(t, 1);
            present_all(0);
        }
        break;
    case 1:
        for (i = 0; i < 39; i++) {
            t = tick_now();
            len = (39 - i) * 16;
            off = 624 - len;
            len >>= 2;
            __asm {
                pushfd
                pushad
                cld
                mov edi, dst
                add edi, off
                mov esi, src
                mov edx, 400
                mov ebx, len
                mov eax, 0x10101010
            row1:
                push edi
                push esi
                stosd
                stosd
                stosd
                stosd
                mov ecx, ebx
                rep movsd
                pop esi
                pop edi
                add esi, 640
                add edi, 640
                dec edx
                jnz row1
                popad
                popfd
            }
            wait_since(t, 1);
            present_all(0);
        }
        break;
    case 2:
        for (i = 0; i < 24; i++) {
            t = tick_now();
            len = (24 - i) * 10240;
            off = 256000 - len;
            len >>= 2;
            __asm {
                pushfd
                pushad
                cld
                mov edi, dst
                mov esi, src
                add esi, off
                mov ecx, len
                rep movsd
                mov ecx, 2560
                mov eax, 0x10101010
                rep stosd
                popad
                popfd
            }
            wait_since(t, 1);
            present_all(0);
        }
        break;
    case 3:
        for (i = 0; i < 39; i++) {
            t = tick_now();
            len = (39 - i) * 16;
            off = 640 - len;
            len >>= 2;
            __asm {
                pushfd
                pushad
                cld
                mov edi, dst
                mov esi, src
                add esi, off
                mov edx, 400
                mov ebx, len
                mov eax, 0x10101010
            row3:
                push edi
                push esi
                mov ecx, ebx
                rep movsd
                stosd
                stosd
                stosd
                stosd
                pop esi
                pop edi
                add esi, 640
                add edi, 640
                dec edx
                jnz row3
                popad
                popfd
            }
            wait_since(t, 1);
            present_all(0);
        }
        break;
    }
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    screen_clear_front(g_front_buffer);
    buffer_clear(g_back_buffer);
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.chr2_r = g_state.chr2_c = g_state.chr2_l = 0xFF;
}

/* The picture goes black line by line in random order, as in_19() brings one in */
// FUNCTION 0x410540
void out_19(void)
{
    int   i, n;
    DWORD t, off;
    BYTE *dst;
    int   k, y;
    BYTE  done[400];

    memset(done, 0, 400);
    buffer_clear(g_back_buffer);
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    for (n = 0; n < 25; n++) {
        t = tick_now();
        for (i = 0; i < 400; i += 25) {
            k = random_byte(2) * 25 / 256;
            for (;;) {
                y = i + k;
                if (done[y] == 0)
                    break;
                k = (k + 1) % 25;
            }
            done[y] = 1;
            if (y >= 0 && y < 400) {
                off = y * 640;
                __asm {
                    pushfd
                    pushad
                    cld
                    mov edi, dst
                    add edi, off
                    mov ecx, 160
                    xor eax, eax
                    rep stosd
                    popad
                    popfd
                }
            }
        }
        present_all(0);
        wait_since(t, 2);
    }
    mem_unlock(g_front_buffer);
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.chr2_r = g_state.chr2_c = g_state.chr2_l = 0xFF;
}
