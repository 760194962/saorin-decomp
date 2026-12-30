/* Transitions to black */
#include "match.h"
#include "state.h"

extern WORD g_low, g_rand_used;
extern WORD g_dither[16];

void  pal_apply(void);
DWORD tick_now(void);
void  wait_since(DWORD t, short n);
void  buffer_clear(HGLOBAL h);
void  present_all(RECT *r);
void  rect_set(RECT *r, int x0, int y0, int x1, int y1);
void  rect_grow(RECT *r, int x0, int y0, int x1, int y1);
WORD  random_byte(WORD mode);

// FUNCTION 0x40F3F0
void out_3(void)
{
    BYTE  done[1000];
    BYTE *dst;
    int   off;
    DWORD t;
    short n, i, k, x, y;

    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    random_byte(1);
    memset(done, 0, 1000);
    t = tick_now();
    rect_set(&g_dirty_rect, 640, 400, 0, 0);
    g_rand_used = 1;
    for (n = 0; n < 1000; n++) {
        random_byte(2);
        x = random_byte(2) * 40 / 256;
        y = random_byte(2) * 25 / 256;
        k = y * 40 + x;
        if (done[k]) {
            for (i = 0; i < 1000; i++) {
                k++;
                if (k >= 1000)
                    k = 0;
                if (!done[k]) {
                    x = k % 40;
                    y = k / 40;
                    break;
                }
            }
        }
        done[k] = 1;
        off = (399 - y * 16) * 640 + x * 16;
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        add edi, off
        mov ecx, 16
        mov eax, 10101010h
    L1:
        stosd
        stosd
        stosd
        stosd
        sub edi, 656
        loop L1
        popad
        popfd
    }
        rect_grow(&g_dirty_rect, x * 16, y * 16, (x + 1) * 16, (y + 1) * 16);
        if (!(n & 31)) {
            wait_since(t, 1);
            present_all(&g_dirty_rect);
            t = tick_now();
        }
    }
    present_all(0);
    mem_unlock(g_front_buffer);
    buffer_clear(g_back_buffer);
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.chr2_r = g_state.chr2_c = g_state.chr2_l = 0xFF;
}

// FUNCTION 0x40F600
void out_4(void)
{
    BYTE *dst, *p, *q;
    DWORD t;
    int   i, n;

    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    for (i = 0; i <= 32; i++) {
        t = tick_now();
        if (i == 0) {
            q = dst + 0x2810;
    __asm {
        pushfd
        pushad
        cld
        mov edi, q
        mov ebx, 12
        mov eax, 10101010h
    L1:
        mov ecx, 20
    L2:
        stosb
        add edi, 31
        loop L2
        add edi, 19840
        dec ebx
        jne L1
        popad
        popfd
    }
        } else {
            n = i;
            p = dst + i + 0x2810;
    __asm {
        pushfd
        pushad
        cld
        mov edi, p
        mov edx, n
        xor dh, dh
        mov eax, 10101010h
    L3:
        cmp dl, 16
        jge L6
        cmp dh, 16
        jge L6
        mov ebx, 13
        cmp dh, 0
        jl L4
        mov ebx, 12
    L4:
        mov ecx, 20
    L5:
        mov byte ptr [edi], al
        add edi, 32
        loop L5
        add edi, 19840
        dec ebx
        jne L4
    L6:
        mov edi, p
        add edi, 639
        mov p, edi
        inc dh
        dec dl
        jne L3
    L7:
        cmp dl, 240
        jl L10
        cmp dh, 16
        jge L10
        mov ebx, 13
        cmp dh, 0
        jl L8
        mov ebx, 12
    L8:
        mov ecx, 20
    L9:
        mov byte ptr [edi], al
        add edi, 32
        loop L9
        add edi, 19840
        dec ebx
        jne L8
    L10:
        mov edi, p
        add edi, -641
        mov p, edi
        dec dl
        dec dh
        jne L7
    L11:
        cmp dl, 240
        jl L14
        cmp dh, 240
        jl L14
        mov ebx, 13
        cmp dh, 0
        jl L12
        mov ebx, 12
    L12:
        mov ecx, 20
    L13:
        mov byte ptr [edi], al
        add edi, 32
        loop L13
        add edi, 19840
        dec ebx
        jne L12
    L14:
        mov edi, p
        add edi, -639
        mov p, edi
        dec dh
        inc dl
        jne L11
    L15:
        cmp dl, 16
        jge L18
        cmp dh, 240
        jl L18
        mov ebx, 13
        cmp dh, 0
        jl L16
        mov ebx, 12
    L16:
        mov ecx, 20
    L17:
        mov byte ptr [edi], al
        add edi, 32
        loop L17
        add edi, 19840
        dec ebx
        jne L16
    L18:
        mov edi, p
        add edi, 641
        mov p, edi
        inc dl
        inc dh
        jne L15
        popad
        popfd
    }
        }
        present_all(0);
        wait_since(t, 3);
    }
    mem_unlock(g_front_buffer);
    buffer_clear(g_back_buffer);
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.chr2_r = g_state.chr2_c = g_state.chr2_l = 0xFF;
}

// FUNCTION 0x40F800
void out_5(void)
{
    BYTE *dst, *p;
    DWORD t;
    int   i, j, n;

    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    for (i = 0; i < 52; i++) {
        t = tick_now();
        for (j = 0; j < 20; j++) {
            n = i - j;
            if (n >= 0) {
                p = dst + j * 32 + n + 0x2810;
                if (n == 0) {
    __asm {
        pushfd
        pushad
        cld
        mov edi, p
        mov eax, 10101010h
        mov ecx, 12
    L1:
        stosb
        add edi, 20479
        loop L1
        popad
        popfd
    }
                } else {
    __asm {
        pushfd
        pushad
        cld
        mov edi, p
        mov edx, n
        xor dh, dh
        mov eax, 10101010h
    L2:
        cmp dl, 16
        jge L4
        cmp dh, 16
        jge L4
        mov ecx, 13
        cmp dh, 0
        jl L3
        mov ecx, 12
    L3:
        stosb
        add edi, 20479
        loop L3
    L4:
        mov edi, p
        add edi, 639
        mov p, edi
        inc dh
        dec dl
        jne L2
    L5:
        cmp dl, 240
        jl L7
        cmp dh, 16
        jge L7
        mov ecx, 13
        cmp dh, 0
        jl L6
        mov ecx, 12
    L6:
        stosb
        add edi, 20479
        loop L6
    L7:
        mov edi, p
        add edi, -641
        mov p, edi
        dec dl
        dec dh
        jne L5
    L8:
        cmp dl, 240
        jl L10
        cmp dh, 240
        jl L10
        mov ecx, 13
        cmp dh, 0
        jl L9
        mov ecx, 12
    L9:
        stosb
        add edi, 20479
        loop L9
    L10:
        mov edi, p
        add edi, -639
        mov p, edi
        dec dh
        inc dl
        jne L8
    L11:
        cmp dl, 16
        jge L13
        cmp dh, 240
        jl L13
        mov ecx, 13
        cmp dh, 0
        jl L12
        mov ecx, 12
    L12:
        stosb
        add edi, 20479
        loop L12
    L13:
        mov edi, p
        add edi, 641
        mov p, edi
        inc dl
        inc dh
        jne L11
        popad
        popfd
    }
                }
            }
        }
        present_all(0);
        wait_since(t, 3);
    }
    mem_unlock(g_front_buffer);
    buffer_clear(g_back_buffer);
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.chr2_r = g_state.chr2_c = g_state.chr2_l = 0xFF;
}

// FUNCTION 0x40FAA0
void out_8(void)
{
    BYTE *dst;
    DWORD t;
    int   x, off;
    short n, i;

    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    for (n = 0; n < 56; n++) {
        t = tick_now();
        rect_set(&g_dirty_rect, 640, 400, 0, 0);
        for (i = 0; i < 16; i++) {
            x = (short)(n * 16 - i * 15);
            off = x;
            if (x >= 0 && x < 640) {
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        add edi, off
        mov ecx, 400
        mov eax, 10101010h
    L1:
        stosb
        add edi, 639
        loop L1
        popad
        popfd
    }
                rect_grow(&g_dirty_rect, x, 0, x + 1, 400);
            }
        }
        present_all(&g_dirty_rect);
        wait_since(t, 2);
    }
    mem_unlock(g_front_buffer);
    buffer_clear(g_back_buffer);
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.chr2_r = g_state.chr2_c = g_state.chr2_l = 0xFF;
}

// FUNCTION 0x40FBD0
void out_9(void)
{
    BYTE *dst;
    DWORD t;
    int   off;
    short n, i, x;

    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    for (n = 0; n < 56; n++) {
        t = tick_now();
        rect_set(&g_dirty_rect, 640, 400, 0, 0);
        for (i = 0; i < 16; i++) {
            x = n * 16 - i * 16;
            if (x >= 0 && x < 640) {
                off = g_dither[i] + x;
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        add edi, off
        mov ecx, 100
        mov eax, 10101010h
    L1:
        stosb
        add edi, 3
        stosb
        add edi, 3
        stosb
        add edi, 3
        stosb
        add edi, 2547
        loop L1
        popad
        popfd
    }
                rect_grow(&g_dirty_rect, x, 0, x + 16, 400);
            }
        }
        present_all(&g_dirty_rect);
        wait_since(t, 2);
    }
    mem_unlock(g_front_buffer);
    buffer_clear(g_back_buffer);
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.chr2_r = g_state.chr2_c = g_state.chr2_l = 0xFF;
}

// FUNCTION 0x40FD30
void out_10(void)
{
    BYTE *dst, *src;
    DWORD t;
    int   i, h, top, bottom, rest;

    pal_apply();
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    for (i = 15; i >= 0; i -= 2) {
        t = tick_now();
        h = i * 400 / 16;
        rest = 400 - h;
        top = rest / 2;
        bottom = rest - top;
        top *= 160;
        bottom *= 160;
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        mov esi, src
        mov ecx, top
        or ecx, ecx
        je L1
        mov eax, 10101010h
        rep stosd
    L1:
        mov ebx, h
        or ebx, ebx
        je L3
    L2:
        mov eax, 400
        mov edx, h
        sub edx, ebx
        mul edx
        xor edx, edx
        div h
        mov edx, 640
        mul edx
        add eax, src
        mov esi, eax
        mov ecx, 160
        rep movsd
        dec ebx
        jne L2
    L3:
        mov ecx, bottom
        or ecx, ecx
        je L4
        mov eax, 10101010h
        rep stosd
    L4:
        popad
        popfd
    }
        present_all(0);
        wait_since(t, 1);
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
}
