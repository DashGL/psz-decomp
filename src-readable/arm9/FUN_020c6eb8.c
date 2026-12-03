// FUN_020c6eb8 - readable. matched: src/arm9/FUN_020c6eb8.c
/* Remove the element at elem_idx from a GameSpy dynamic array by shifting trailing elements down. */
#include "psz_upper_v2.h"

u32 GsArray_DeleteAt(GsArray *array, s32 elem_idx)
{
    s32 last_idx = UPPER2_TO_U32(array->count) - 1;
    void *dst_slot;
    void *src_slot;
    u32 new_count;
    if (elem_idx < last_idx) {
        dst_slot = GsArray_Nth(array, elem_idx);
        src_slot = GsArray_Nth(array, UPPER2_TO_U32(elem_idx) + 1);
        Upper2_MemMove(dst_slot, src_slot, (UPPER2_TO_U32(last_idx) - elem_idx) * UPPER2_TO_U32(array->elem_size));
    }
    new_count = UPPER2_TO_U32(array->count) - 1;
    array->count = new_count;
    return new_count;
}
