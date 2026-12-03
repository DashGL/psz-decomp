// FUN_020c6f00 - readable. matched: src/arm9/FUN_020c6f00.c
/* Destroy the existing element at elem_idx and overwrite it with new element bytes. */
#include "psz_upper_v2.h"

void *GsArray_FreeAndReplaceAt(GsArray *array, const void *elem, s32 elem_idx)
{
    GsArray_FreeElementAt(array, elem_idx);
    return GsArray_ReplaceAt(array, elem, elem_idx);
}
