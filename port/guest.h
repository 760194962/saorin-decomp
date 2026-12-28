/* The 32-bit memory the program runs on (see tools/port.py; for LVNSX.EXE, recomp_rt.h).
 *   0x00100000 .. 0x00200000  stack
 *   0x00400000 .. +0x80000    the image of the exe, loaded from the user's own file: only its data is used
 *   0x00480000 ..             the string constants of the decompiled sources (SAORIN.EXE)
 *   0x10000000 .. +HEAP       heap (GlobalAlloc) */
#ifndef GUEST_H
#define GUEST_H
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifdef LVNSX
#define EXE_NAME "LVNSX.EXE"
#define SCR_H 400              /* the picture is 640 x SCR_H */
#else
#define EXE_NAME "SAORIN.EXE"
#define SCR_H 480
#endif

#define RC_STK_LO   0x00100000u
#define RC_STK_TOP  0x00200000u
#define RC_IMG_VA   0x00400000u
#define RC_IMG_SZ   0x00100000u
#define RC_STR_VA   0x00480000u
#define RC_HEAP_VA  0x10000000u
#define RC_HEAP_SZ  0x04000000u   /* 64 MiB */

extern uint32_t eax, esp;         /* a call by address or into Windows: arguments on the stack, result in eax */
extern uint8_t *rc_img, *rc_heap, *rc_stk;
uint8_t *rc_ptr_slow(uint32_t a, uint32_t n, int write);

static inline uint8_t *rc_ptr(uint32_t a, uint32_t n, int write) {
    if (a - RC_HEAP_VA <= RC_HEAP_SZ - n) return rc_heap + (a - RC_HEAP_VA);
    if (a - RC_IMG_VA <= RC_IMG_SZ - n) return rc_img + (a - RC_IMG_VA);
    if (a - RC_STK_LO <= (RC_STK_TOP - RC_STK_LO) - n) return rc_stk + (a - RC_STK_LO);
    return rc_ptr_slow(a, n, write);
}
static inline uint32_t RD(uint32_t a, int n) {
    const uint8_t *p = rc_ptr(a, (uint32_t)n, 0);
    if (n == 4) { uint32_t v; memcpy(&v, p, 4); return v; }
    if (n == 2) { uint16_t v; memcpy(&v, p, 2); return v; }
    return *p;
}
static inline void WR(uint32_t a, int n, uint32_t v) {
    uint8_t *p = rc_ptr(a, (uint32_t)n, 1);
    if (n == 4) memcpy(p, &v, 4);
    else if (n == 2) { uint16_t w = (uint16_t)v; memcpy(p, &w, 2); }
    else *p = (uint8_t)v;
}
#define PUSH(v) do { uint32_t v_ = (uint32_t)(v); esp -= 4; WR(esp, 4, v_); } while (0)
#define STR(n) (RC_STR_VA + (n))
#define CARRY(a, b) cf = (uint32_t)((a) + (b)) < (uint32_t)(a)

/* rt.c */
int      rc_load_image(const uint8_t *pe, size_t len, char *err, size_t errlen);
uint32_t rc_callback(uint32_t fn, int n, const uint32_t *args);   /* calls the program by address, as Windows does */
int32_t  s_strcmp(uint32_t a, uint32_t b);

/* written by tools/port.py; for LVNSX.EXE in rt.c */
int guest_call(uint32_t fn);
extern const uint8_t k_strings[];
extern const uint32_t k_strings_size;

/* win32.c */
int  rc_win32_init(const char *game_dir, const char *save_dir, int scale);
void rc_win32_quit(void);
void x86_api(int i);              /* the Windows function number i of api.h, arguments on the stack */
#endif
