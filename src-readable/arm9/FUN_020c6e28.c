// FUN_020c6e28 - readable. matched: src/arm9/FUN_020c6e28.c
/* Append an element to the end of a non-NULL GameSpy dynamic array. */
#include "psz_upper_v2.h"

void GsArray_Append(GsArray *array, const void *elem)
{
    if (array)
        GsArray_InsertAt(array, elem, array->count);
}
