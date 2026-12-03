// FUN_020c6e84 - readable. matched: src/arm9/FUN_020c6e84.c
/* Insert an element into a sorted GameSpy dynamic array at its binary-search position. */
#include "psz_upper_v2.h"

void GsArray_InsertSorted(GsArray *array, const void *elem, GsCompareFn compare)
{
    s32 found_flag;
    char *insert_pos = GsArray_BinarySearch(elem, array->data, array->count, array->elem_size, compare, &found_flag);
    GsArray_InsertAt(array, elem, (insert_pos - array->data) / array->elem_size);
}
