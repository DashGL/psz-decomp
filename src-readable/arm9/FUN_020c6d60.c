// FUN_020c6d60 - readable. matched: src/arm9/FUN_020c6d60.c
/* Invoke a GameSpy dynamic array's element destructor callback on the element at index. */
#include "psz_upper_v2.h"

void GsArray_FreeElementAt(GsArray *array, s32 elem_idx)
{
    if (array->elem_free)
        array->elem_free(GsArray_Nth(array, elem_idx));
}
