// FUN_020c7050 - readable. matched: src/arm9/FUN_020c7050.c
/* Perform lower-bound binary search over sorted fixed-stride elements, setting out_found on match. */
#include "psz_upper_v7.h"

void *GsArray_BinarySearch(const void *key, const char *base, s32 elem_count, s32 elem_size, GsCompareFn comp_fn, s32 *out_found)
{
    s32 left_idx = 0;
    s32 right_idx = elem_count - 1;
    *out_found = 0;
    for (; left_idx <= right_idx;) {
        s32 mid_idx = (left_idx + right_idx) >> 1;
        s32 cmp_val = comp_fn(base + mid_idx * elem_size, key);
        if (cmp_val == 0)
            *out_found = 1;
        if (cmp_val < 0)
            left_idx = mid_idx + 1;
        else
            right_idx = mid_idx - 1;
    }
    return UPPER7_TO_VOIDPTR(base + left_idx * elem_size);
}
