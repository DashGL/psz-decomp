// FUN_020be5d4 - readable. matched: src/arm9/FUN_020be5d4.c
/* Copy a 36-byte shape geometry block into a live collision payload at shape_idx. */
#include <psz_engine_ext.h>

void ColTable_SetShapeGeom(ColSlot *col_table, u32 handle, s32 shape_idx,
                           const ColShapeGeom *src_geom)
{
    ColPayload *rec = ColTable_GetLivePayload(col_table, handle);

    if (rec)
        ColPayload_CopyShapeBlock(rec, shape_idx, src_geom);
}
