/* The program's memory and the calls into it (see guest.h). */
#include "guest.h"
#include <stdio.h>
#include <stdlib.h>

uint32_t eax, esp;
uint8_t *rc_img, *rc_heap, *rc_stk;

uint8_t *rc_ptr_slow(uint32_t a, uint32_t n, int write) {
    static uint8_t junk[64];
    static unsigned count;
    if (count++ < 32) fprintf(stderr, "[guest] %s of %u bytes at 0x%08x, outside its memory\n", write ? "write" : "read", n, a);
    memset(junk, 0, sizeof junk);
    return junk;
}

/* The sections of SAORIN.EXE at 0x400000, and the string constants after it. */
int rc_load_image(const uint8_t *pe, size_t len, char *err, size_t errlen) {
    #define U16(o) ((uint32_t)pe[o] | (uint32_t)pe[(o) + 1] << 8)
    #define U32(o) (U16(o) | U16((o) + 2) << 16)
    uint32_t h = len < 0x400 || pe[0] != 'M' || pe[1] != 'Z' ? 0xffffffu : U32(0x3c);
    /* the 1996-11-05 build this was made from; the _inmm music patch only changes a name in it */
    if (len != 363008 || h + 0xf8 > len || U32(h) != 0x4550u || U32(h + 24 + 28) != RC_IMG_VA || U32(h + 24 + 56) != 0x66000u) {
        snprintf(err, errlen, "SAORIN.EXE is not the version this was built from");
        return -1;
    }
    rc_img = (uint8_t *)calloc(1, RC_IMG_SZ);
    rc_heap = (uint8_t *)calloc(1, RC_HEAP_SZ);
    rc_stk = (uint8_t *)calloc(1, RC_STK_TOP - RC_STK_LO);
    if (!rc_img || !rc_heap || !rc_stk) { snprintf(err, errlen, "out of memory"); return -1; }
    uint32_t nsec = U16(h + 6), first = h + 24 + U16(h + 20);
    for (uint32_t i = 0; i < nsec; i++) {
        uint32_t o = first + 40 * i, va = U32(o + 12), n = U32(o + 16), from = U32(o + 20);
        if (from > len || n > len - from || va > 0x80000u || n > 0x80000u - va) { snprintf(err, errlen, "SAORIN.EXE is damaged"); return -1; }
        memcpy(rc_img + va, pe + from, n);
    }
    memcpy(rc_img + (RC_STR_VA - RC_IMG_VA), k_strings, k_strings_size);
    return 0;
}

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
