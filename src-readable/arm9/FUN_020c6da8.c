// FUN_020c6da8 - readable. matched: src/arm9/FUN_020c6da8.c
/* Allocate and initialize a new GameSpy dynamic array with optional backing buffer. */
#include "psz_upper_v2.h"

GsArray *GsArray_New(s32 elem_size, s32 init_cap, GsElemFreeFn free_fn)
{
    GsArray *array = GsMem_Alloc(sizeof(GsArray));
    if (!init_cap)
        init_cap = GS_ARRAY_DEFAULT_CAP;
    array->count = 0;
    array->capacity = init_cap;
    array->elem_size = elem_size;
    array->grow_by = init_cap;
    array->elem_free = free_fn;
    if (array->capacity)
        array->data = GsMem_Alloc(array->capacity * array->elem_size);
    else
        array->data = 0;
    return array;
}
