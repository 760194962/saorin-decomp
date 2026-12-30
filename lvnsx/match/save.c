/* The scrambling of a save file */
#include "match.h"
#include "state.h"

WORD random_byte(WORD mode);

#define SAVE_SIZE 4206u

// FUNCTION 0x404A90
void save_encode(State *s)
{
    BYTE *p; WORD sum; BYTE k; short i;

    random_byte(1);
    for (i = 0; i < 16; i++) {          /* the first 32 bytes are noise */
        ((WORD *)s)[i] = (random_byte(2) << 8) + random_byte(2);
    }
    memset(s->a0 + 32, 0, 5);
    s->sum = 0;
    s->key = 0;
    sum = 0;
    p = (BYTE *)s;
    for (i = 0; i < SAVE_SIZE; i++)
        sum += *p++;
    s->sum = sum;
    p = (BYTE *)s;
    k = random_byte(1);
    for (i = 0; i < SAVE_SIZE; i++) {
        *p++ += k;
        k -= 0x57;
    }
}

// FUNCTION 0x404B30
int save_decode(State *s)
{
    BYTE *p; BYTE k; WORD want, sum; short i;

    k = s->key;
    p = (BYTE *)s + SAVE_SIZE;
    for (i = 0; i < SAVE_SIZE; i++) {
        p--; *p -= k;
        k += 0x57;
    }
    want = s->sum;
    s->key = 0;
    s->sum = 0;
    sum = 0;
    p = (BYTE *)s;
    for (i = 0; i < SAVE_SIZE; i++)
        sum += *p++;
    sum -= want;
    return sum == 0;
}
