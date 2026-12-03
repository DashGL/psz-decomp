// FUN_020c6e0c - readable. matched: src/arm9/FUN_020c6e0c.c
/* Return the current element count of a GameSpy dynamic array. */
#include "psz_upper_v1.h"

s32 GsArray_GetLength(GsArray *array)
{
    return array->count;
}
