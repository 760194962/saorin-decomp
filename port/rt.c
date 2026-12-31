/* The program's memory and the calls into it (see guest.h). */
#include "guest.h"
#include <stdio.h>
#include <stdlib.h>

#ifdef LVNSX
#include "winapi.h"
#include "recomp_rt.h"
uint32_t ecx, edx, ebx, ebp, esi, edi;
int zf, sf, cf, of;
volatile uint32_t x86_fn;
#define EXE_LEN 95744
#define EXE_IMG RC_IMG_SIZE
#else
#define EXE_LEN 363008
#define EXE_IMG 0x66000u
#endif

uint32_t eax, esp;
uint8_t *rc_img, *rc_heap, *rc_stk;

uint8_t *rc_ptr_slow(uint32_t a, uint32_t n, int write) {
    static uint8_t junk[64];
    static unsigned count;
    if (count++ < 32) fprintf(stderr, "[guest] %s of %u bytes at 0x%08x, outside its memory\n", write ? "write" : "read", n, a);
    memset(junk, 0, sizeof junk);
    return junk;
}

/* The sections of the exe at 0x400000; after SAORIN.EXE's the string constants. */
int rc_load_image(const uint8_t *pe, size_t len, char *err, size_t errlen) {
    #define U16(o) ((uint32_t)pe[o] | (uint32_t)pe[(o) + 1] << 8)
    #define U32(o) (U16(o) | U16((o) + 2) << 16)
    uint32_t h = len < 0x400 || pe[0] != 'M' || pe[1] != 'Z' ? 0xffffffu : U32(0x3c);
    /* the 1996-11-05 build this was made from (LVNSX.EXE: 1996-10-28); the _inmm music patch only changes a name in it */
    if (len != EXE_LEN || h + 0xf8 > len || U32(h) != 0x4550u || U32(h + 24 + 28) != RC_IMG_VA || U32(h + 24 + 56) != EXE_IMG) {
        snprintf(err, errlen, EXE_NAME " is not the version this was built from");
        return -1;
    }
    rc_img = (uint8_t *)calloc(1, RC_IMG_SZ);
    rc_heap = (uint8_t *)calloc(1, RC_HEAP_SZ);
    rc_stk = (uint8_t *)calloc(1, RC_STK_TOP - RC_STK_LO);
    if (!rc_img || !rc_heap || !rc_stk) { snprintf(err, errlen, "out of memory"); return -1; }
    uint32_t nsec = U16(h + 6), first = h + 24 + U16(h + 20);
    { uint32_t hn = U32(h + 24 + 60); memcpy(rc_img, pe, hn < 0x1000u && hn <= len ? hn : 0); }   /* the headers, as Windows maps them: the resources are found from there */
    for (uint32_t i = 0; i < nsec; i++) {
        uint32_t o = first + 40 * i, va = U32(o + 12), n = U32(o + 16), from = U32(o + 20);
        if (from > len || n > len - from || va > 0x80000u || n > 0x80000u - va) { snprintf(err, errlen, EXE_NAME " is damaged"); return -1; }
        memcpy(rc_img + va, pe + from, n);
    }
#ifdef LVNSX
    for (uint32_t s = RC_IAT_LO; s < RC_IAT_HI; s += 4) if (RD(s, 4)) WR(s, 4, RC_API_TAG | s);
#endif
#if !defined(LVNSX) || defined(LVNSX_SRC)
    memcpy(rc_img + (RC_STR_VA - RC_IMG_VA), k_strings, k_strings_size);
#endif
    return 0;
}

#ifdef LVNSX
#undef x86_api
void x86_bad(uint32_t where) { fprintf(stderr, "[guest] a path not translated, at 0x%x\n", (unsigned)where); }

void x86_import(uint32_t slot) {
    static const struct { uint32_t slot; int api; } k[] = {
#define X(a, n) { a, API_##n },
#include "../lvnsx/imports.h"
#undef X
    };
    static uint8_t at[(RC_IAT_HI - RC_IAT_LO) / 4];   /* 1 + number in api.h */
    _Static_assert(API_COUNT < 255, "at[] is too small");
    if (!at[(k[0].slot - RC_IAT_LO) / 4])
        for (size_t i = 0; i < sizeof k / sizeof *k; i++) at[(k[i].slot - RC_IAT_LO) / 4] = (uint8_t)(k[i].api + 1);
    if (slot - RC_IAT_LO >= RC_IAT_HI - RC_IAT_LO || !at[(slot - RC_IAT_LO) / 4]) {
        fprintf(stderr, "[guest] call through 0x%x, not an import\n", (unsigned)slot);
        esp += 4; eax = 0;
        return;
    }
    x86_api(at[(slot - RC_IAT_LO) / 4] - 1);
}

#ifdef LVNSX_SRC   /* built from lvnsx/match by tools/port.py --lvnsx, not from lvnsx/exe.c */
int src_call(uint32_t fn);
#define x86_dispatch_any src_call
#endif
int guest_call(uint32_t fn) {
    if ((fn & 0xff000000u) == RC_API_TAG) { x86_import(fn & 0x00ffffffu); return 1; }
    return x86_dispatch_any(fn);
}

void x86_icall(uint32_t t) {
    if (guest_call(t)) return;
    fprintf(stderr, "[guest] call to unknown 0x%08x from 0x%x\n", (unsigned)t, (unsigned)x86_fn);
    esp += 4;
    eax = 0;
}
#endif

uint32_t rc_callback(uint32_t fn, int n, const uint32_t *args) {
    uint32_t sp0 = esp;
    for (int i = n - 1; i >= 0; i--) PUSH(args[i]);
    PUSH(0u);   /* return address */
    if (!guest_call(fn)) { fprintf(stderr, "[guest] call to unknown 0x%08x\n", (unsigned)fn); eax = 0; }
    esp = sp0;
    return eax;
}

int32_t s_strcmp(uint32_t a, uint32_t b) {
    for (;; a++, b++) {
        uint32_t x = RD(a, 1), y = RD(b, 1);
        if (x != y) return x < y ? -1 : 1;
        if (!x) return 0;
    }
}
