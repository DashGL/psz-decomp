// FUN_020c6f30 - readable. matched: src/arm9/FUN_020c6f30.c
/* Search a GameSpy DArray from start_idx using binary or linear search, returning index or -1. */
#include "psz_upper_v7.h"

s32 GsArray_Search(GsArray *array, const void *key, void *comp_fn, u32 start_idx, s32 sorted)
{
    s32 found_flag = 1;
    u32 elem_count;
    void *match_ptr;
    if (!array || !(elem_count = array->count))
        return -1;
    if (sorted)
        match_ptr = GsArray_BinarySearch(key, GsArray_Nth(array, start_idx), elem_count - start_idx, array->elem_size, comp_fn, &found_flag);
    else
        match_ptr = GsArray_LinearSearch(key, GsArray_Nth(array, start_idx), elem_count - start_idx, array->elem_size, comp_fn);
    if (match_ptr && found_flag)
        return UPPER7_U32_DIFF(match_ptr, array->data_addr) / array->elem_size;
    return -1;
}
