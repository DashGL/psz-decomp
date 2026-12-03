// FUN_020c6d90 - readable. matched: src/arm9/FUN_020c6d90.c
/* Copy element bytes into a GameSpy dynamic array slot at elem_idx. */
#include "psz_upper_v2.h"

void *GsArray_ReplaceAt(GsArray *array, const void *elem, s32 elem_idx)
{
    void *dst_slot = GsArray_Nth(array, elem_idx);
    return Upper2_MemCpy(dst_slot, elem, array->elem_size);
}
