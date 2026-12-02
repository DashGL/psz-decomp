// FUN_020beee4 - readable. matched: src/arm9/FUN_020beee4.c
/* Return the indexed 52-byte ColShape of a live handle after bounds-checking against shape count. */
#include <psz_engine_ext.h>

ColShape *ColTable_GetLiveShape(ColSlot *col_table, u32 handle, s32 shape_idx)
{
    ColPayload *rec = ColTable_GetLivePayload(col_table, handle);

    if (rec && shape_idx >= 0) {
        if (shape_idx < ColTable_GetShapeCount(col_table, handle))
            return &rec->storage.shapes[shape_idx];
    }
    return 0;
}
