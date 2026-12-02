// FUN_020be570 - readable. matched: src/arm9/FUN_020be570.c
/* Return the number of collision shapes attached to an active handle, or 0 if invalid. */
#include <psz_engine_ext.h>

s32 ColTable_GetShapeCount(ColSlot *col_table, u32 handle)
{
    ColPayload *rec = ColTable_GetActivePayload(col_table, handle);

    if (rec)
        return rec->storage.shape_count;
    return 0;
}
