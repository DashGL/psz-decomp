// FUN_020c6fa8 - readable. matched: src/arm9/FUN_020c6fa8.c
/* Visit every element of a GameSpy dynamic array in reverse order. */
#include "psz_upper_v2.h"

void GsArray_MapBackwards(GsArray *array, GsArrayMapFn visitor, void *context)
{
    s32 elem_idx;
    for (elem_idx = array->count - 1; elem_idx >= 0; elem_idx--)
        visitor(GsArray_Nth(array, elem_idx), context);
}
