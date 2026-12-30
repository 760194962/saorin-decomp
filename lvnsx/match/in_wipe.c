#include "match.h"
#include <string.h>

void  pal_apply(void);
void  present_all(RECT *r);
DWORD tick_now(void);
void  wait_since(DWORD t, short n);
WORD  random_byte(WORD mode);

/* The new picture slides in over the old one, which stays where it is: from the top, the left, the bottom or the right */
// FUNCTION 0x407410
void in_wipe(short dir)
{
    DWORD len;
    int   i;
    DWORD t, off;
    BYTE *src, *dst;

    pal_apply();
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    switch (dir) {
    case 0:
        for (i = 16; i <= 400; i += 16) {
            t = tick_now();
            len = i * 640;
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
                popad
                popfd
            }
            wait_since(t, 1);
            present_all(0);
        }
        break;
    case 1:
        for (i = 1; i <= 40; i++) {
            t = tick_now();
            len = i * 16;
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
            row1:
                push edi
                push esi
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
        for (i = 16; i <= 400; i += 16) {
            t = tick_now();
            len = i * 640;
            off = 256000 - len;
            len >>= 2;
            __asm {
                pushfd
                pushad
                cld
                mov edi, dst
                mov esi, src
                add edi, off
                mov ecx, len
                rep movsd
                popad
                popfd
            }
            wait_since(t, 1);
            present_all(0);
        }
        break;
    case 3:
        for (i = 1; i <= 40; i++) {
            t = tick_now();
            len = i * 16;
            off = 640 - len;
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
            row3:
                push edi
                push esi
                mov ecx, ebx
                rep movsd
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
}

/* The new picture appears line by line in random order: each of 25 steps brings one line of every 25 */
// FUNCTION 0x407930
void in_19(void)
{
    int   i;
    DWORD off;
    int   n;
    DWORD t;
    BYTE *src, *dst;
    int   k, y;
    BYTE  done[400];

    pal_apply();
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    memset(done, 0, 400);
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
                    mov esi, src
                    add esi, off
                    mov ecx, 160
                    rep movsd
                    popad
                    popfd
                }
            }
        }
        present_all(0);
        wait_since(t, 2);
    }
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
}
