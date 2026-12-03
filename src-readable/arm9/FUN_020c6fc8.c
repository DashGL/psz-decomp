// FUN_020c6fc8 - readable. matched: src/arm9/FUN_020c6fc8.c
/* Walk a GameSpy dynamic array backwards and return the first element for which predicate returns 0. */
#include "psz_upper_v2.h"

void *GsArray_MapBackwards2(GsArray *array, GsArrayMap2Fn predicate, void *context)
{
    s32 elem_idx;
    for (elem_idx = array->count - 1; elem_idx >= 0; elem_idx--) {
        void *elem = GsArray_Nth(array, elem_idx);
        if (!predicate(elem, context))
            return elem;
    }
    return 0;
}
