// FUN_020c6e38 - readable. matched: src/arm9/FUN_020c6e38.c
/* Insert an element into a GameSpy DArray at index, growing and shifting tail elements. */
#include "psz_upper_v7.h"

void GsArray_InsertAt(GsArray *array, const void *elem, s32 insert_idx)
{
    s32 new_count;
    s32 prev_count;
    if (array->count == array->capacity)
        GsArray_Grow(array);
    new_count = array->count + 1;
    prev_count = new_count - 1;
    array->count = new_count;
    if (insert_idx < prev_count) {
        void *dst_elem = GsArray_Nth(array, insert_idx + 1);
        void *src_elem = GsArray_Nth(array, insert_idx);
        Upper7_MemMove(dst_elem, src_elem, array->elem_size * (prev_count - insert_idx));
    }
    GsArray_ReplaceAt(array, elem, insert_idx);
}
