#include "match.h"

// FUNCTION 0x407E30
void *mem_lock(HGLOBAL h)
{
    return GlobalLock(h);
}

// FUNCTION 0x407E40
void *mem_wire(HGLOBAL h)
{
    return GlobalWire(h);
}

// FUNCTION 0x407E50
void mem_unlock(HGLOBAL h)
{
    GlobalUnlock(h);
}

// FUNCTION 0x407E60
void mem_unwire(HGLOBAL h)
{
    GlobalUnWire(h);
}

/* The address of a block that may be locked already: the lock count is left as it was, unless it was 0. */
extern int ctx_mem_lock_once_0,ctx_mem_lock_once_1,ctx_mem_lock_once_2,ctx_mem_lock_once_3;
// FUNCTION 0x407E70
void *mem_lock_once(HGLOBAL h)
{
    void *p;

    p = GlobalLock(h);
    if (!GlobalUnlock(h))
        p = GlobalLock(h);
    return p;
}

int  mem_free(HGLOBAL h);

// FUNCTION 0x40BB80
int handle_free(HGLOBAL *h)
{
    if (*h) {
        mem_unlock(*h);
        mem_free(*h);
        *h = 0;
    }
}
