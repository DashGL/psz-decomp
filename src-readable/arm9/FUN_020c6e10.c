// FUN_020c6e10 - readable. matched: src/arm9/FUN_020c6e10.c
/* Return a pointer to the element at elem_idx in a GameSpy dynamic array, or NULL if out of bounds. */
#include "psz_upper_v2.h"

void *GsArray_Nth(GsArray *array, s32 elem_idx)
{
    if (elem_idx < 0 || elem_idx >= array->count)
        return 0;
    return array->data + UPPER2_TO_U32(array->elem_size) * UPPER2_TO_U32(elem_idx);
}
