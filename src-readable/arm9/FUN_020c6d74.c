// FUN_020c6d74 - readable. matched: src/arm9/FUN_020c6d74.c
/* Grow a GameSpy dynamic array's backing buffer by its configured grow_by increment. */
#include "psz_upper_v2.h"

void GsArray_Grow(GsArray *array)
{
    array->capacity += array->grow_by;
    array->data = GsMem_Realloc(array->data, array->capacity * array->elem_size);
}
