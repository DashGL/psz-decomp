// FUN_020be58c - readable. matched: src/arm9/FUN_020be58c.c
/* Overwrite a full 52-byte collision shape entry for a live handle when the index is valid. */
#include <psz_engine_ext.h>

void ColTable_SetShape(ColSlot *col_table, u32 handle, s32 shape_idx, const ColShape *src_shape)
{
    ColShape *dst_shape = ColTable_GetLiveShape(col_table, handle, shape_idx);

    if (dst_shape) {
        dst_shape->header_a = src_shape->header_a;
        dst_shape->header_b = src_shape->header_b;
        dst_shape->header_c = src_shape->header_c;
        dst_shape->geom = src_shape->geom;
        dst_shape->flags = src_shape->flags;
    }
}
