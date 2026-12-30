/* What lvnsx/exe.c, LVNSX.EXE translated instruction by instruction by tools/lift.py, runs on: the memory of
 * guest.h, the processor's registers and flags, and calls through the import table. */
#ifndef RECOMP_RT_H
#define RECOMP_RT_H
#include "guest.h"
#include "../lvnsx/program.h"
#include "x86_flags.h"

extern uint32_t ecx, edx, ebx, ebp, esi, edi;
extern volatile uint32_t x86_fn;   /* the function last entered */
#define RC_API_TAG 0xf0000000u     /* an import slot holds this and its own address: calling that calls the function */

void x86_bad(uint32_t where);
#define X86_BAD(a) x86_bad(a)
void x86_import(uint32_t slot);    /* esp points at the return address; the function pops it and its arguments */
int rc_hook(uint32_t fn);            /* lvnsx_save.c: 1: the function returns at once */
void x86_icall(uint32_t target);   /* the same, for a call through a register or memory */
int  x86_dispatch_any(uint32_t fn);
void x86_dispatch(uint32_t fn);
static inline int x86_pf(void) { return 0; }   /* never looked at */
#define x86_api(slot) x86_import(slot)
#endif
