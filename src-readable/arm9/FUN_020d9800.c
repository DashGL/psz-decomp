// FUN_020d9800 - readable. matched: src/arm9/FUN_020d9800.c
/* Release all interned popular value strings and free the popular-values array. */
#include "psz_upper_v5.h"

void SbServerList_FreePopularValues(SbServerList *list)
{
    s32 val_idx;
    if (list->popular_values) {
        for (val_idx = 0; val_idx < GsArray_GetLength(list->popular_values); val_idx++) {
            const char **entry_ptr = GsArray_Nth(list->popular_values, val_idx);
            SbServer_ReleaseKeyString(list, *entry_ptr);
        }
        GsArray_Free(list->popular_values);
        list->popular_values = 0;
    }
}
