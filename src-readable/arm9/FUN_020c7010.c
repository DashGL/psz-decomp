// FUN_020c7010 - readable. matched: src/arm9/FUN_020c7010.c
/* Linearly search an array buffer for the first element matching key via compare. */
#include "psz_upper_v2.h"

void *GsArray_LinearSearch(const void *key, char *base, s32 count, s32 stride, GsCompareFn compare)
{
    s32 elem_idx;
    for (elem_idx = 0; elem_idx < count; elem_idx++)
        if (!compare(key, base + elem_idx * stride))
            return base + stride * elem_idx;
    return 0;
}
