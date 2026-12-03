// FUN_020c6eec - readable. matched: src/arm9/FUN_020c6eec.c
/* Destroy the element at elem_idx and delete its slot from a GameSpy dynamic array. */
#include "psz_upper_v2.h"

void GsArray_FreeAndDeleteAt(GsArray *array, s32 elem_idx)
{
    GsArray_FreeElementAt(array, elem_idx);
    GsArray_DeleteAt(array, elem_idx);
}
