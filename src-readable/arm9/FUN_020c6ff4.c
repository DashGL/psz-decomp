// FUN_020c6ff4 - readable. matched: src/arm9/FUN_020c6ff4.c
/* Destroy and delete every element from a GameSpy dynamic array in reverse order. */
#include "psz_upper_v2.h"

void GsArray_Clear(GsArray *array)
{
    s32 elem_idx;
    for (elem_idx = GsArray_GetLength(array) - 1; elem_idx >= 0; elem_idx--)
        GsArray_FreeAndDeleteAt(array, elem_idx);
}
