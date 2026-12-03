// FUN_020c6f1c - readable. matched: src/arm9/FUN_020c6f1c.c
/* Sort all elements in a GameSpy dynamic array in place using qsort. */
#include "psz_upper_v2.h"

void GsArray_Sort(GsArray *array, GsCompareFn compare)
{
    Upper2_QSort(array->data, array->count, array->elem_size, compare);
}
