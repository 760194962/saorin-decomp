#include "match.h"

// FUNCTION 0x407E30
void *mem_lock(HGLOBAL h)
{
    return GlobalLock(h);
}

