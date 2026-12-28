/* The Windows functions of api.h as the translated sources call them: the arguments go on the emulated stack,
 * the last one first. */
#ifndef WINAPI_H
#define WINAPI_H
#include "guest.h"

enum {
#define X(n, c) API_##n,
#include "api.h"
#undef X
    API_COUNT
};

#define W0(f) static inline int32_t f(void) { PUSH(0); x86_api(API_##f); return (int32_t)eax; }
#define W1(f) static inline int32_t f(int32_t a0) { PUSH(a0); PUSH(0); x86_api(API_##f); return (int32_t)eax; }
#define W2(f) static inline int32_t f(int32_t a0, int32_t a1) { PUSH(a1); PUSH(a0); PUSH(0); x86_api(API_##f); return (int32_t)eax; }
#define W3(f) static inline int32_t f(int32_t a0, int32_t a1, int32_t a2) { PUSH(a2); PUSH(a1); PUSH(a0); PUSH(0); x86_api(API_##f); return (int32_t)eax; }
#define W4(f) static inline int32_t f(int32_t a0, int32_t a1, int32_t a2, int32_t a3) { PUSH(a3); PUSH(a2); PUSH(a1); PUSH(a0); PUSH(0); x86_api(API_##f); return (int32_t)eax; }
#define W5(f) static inline int32_t f(int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4) { PUSH(a4); PUSH(a3); PUSH(a2); PUSH(a1); PUSH(a0); PUSH(0); x86_api(API_##f); return (int32_t)eax; }
#define W6(f) static inline int32_t f(int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5) { PUSH(a5); PUSH(a4); PUSH(a3); PUSH(a2); PUSH(a1); PUSH(a0); PUSH(0); x86_api(API_##f); return (int32_t)eax; }
#define W7(f) static inline int32_t f(int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6) { PUSH(a6); PUSH(a5); PUSH(a4); PUSH(a3); PUSH(a2); PUSH(a1); PUSH(a0); PUSH(0); x86_api(API_##f); return (int32_t)eax; }
#define W8(f) static inline int32_t f(int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7) { PUSH(a7); PUSH(a6); PUSH(a5); PUSH(a4); PUSH(a3); PUSH(a2); PUSH(a1); PUSH(a0); PUSH(0); x86_api(API_##f); return (int32_t)eax; }
#define W12(f) static inline int32_t f(int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9, int32_t a10, int32_t a11) { PUSH(a11); PUSH(a10); PUSH(a9); PUSH(a8); PUSH(a7); PUSH(a6); PUSH(a5); PUSH(a4); PUSH(a3); PUSH(a2); PUSH(a1); PUSH(a0); PUSH(0); x86_api(API_##f); return (int32_t)eax; }
#define W13(f) static inline int32_t f(int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9, int32_t a10, int32_t a11, int32_t a12) { PUSH(a12); PUSH(a11); PUSH(a10); PUSH(a9); PUSH(a8); PUSH(a7); PUSH(a6); PUSH(a5); PUSH(a4); PUSH(a3); PUSH(a2); PUSH(a1); PUSH(a0); PUSH(0); x86_api(API_##f); return (int32_t)eax; }
#define W14(f) static inline int32_t f(int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9, int32_t a10, int32_t a11, int32_t a12, int32_t a13) { PUSH(a13); PUSH(a12); PUSH(a11); PUSH(a10); PUSH(a9); PUSH(a8); PUSH(a7); PUSH(a6); PUSH(a5); PUSH(a4); PUSH(a3); PUSH(a2); PUSH(a1); PUSH(a0); PUSH(0); x86_api(API_##f); return (int32_t)eax; }
#define X(n, c) W##c(n)
#include "api.h"
#undef X
#endif
