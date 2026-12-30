#include "match3.h"

// FUNCTION 0x40BE40
void rect_set(RECT *r, int left, int top, int right, int bottom)
{
    r->left = left;
    r->top = top;
    r->right = right;
    r->bottom = bottom;
}

// FUNCTION 0x40BEA0
void rect_union(RECT *dst, RECT *src)
{
    if (dst->left > src->left)
        dst->left = src->left;
    if (dst->top > src->top)
        dst->top = src->top;
    if (dst->right < src->right)
        dst->right = src->right;
    if (dst->bottom < src->bottom)
        dst->bottom = src->bottom;
}

// FUNCTION 0x40BEE0
void rect_copy(RECT *dst, RECT *src)
{
    dst->left = src->left;
    dst->top = src->top;
    dst->right = src->right;
    dst->bottom = src->bottom;
}
