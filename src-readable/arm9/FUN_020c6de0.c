// FUN_020c6de0 - readable. matched: src/arm9/FUN_020c6de0.c
/* Destroy all elements in a GameSpy dynamic array, then free its data buffer and header. */
#include "psz_upper_v2.h"

void GsArray_Free(GsArray *array)
{
    s32 elem_idx;
    for (elem_idx = 0; elem_idx < array->count; elem_idx++)
        GsArray_FreeElementAt(array, elem_idx);
    GsMem_Free(array->data);
    GsMem_Free(array);
}
