// FUN_020be5c0 - readable. matched: src/arm9/FUN_020be5c0.c
/* Return a pointer to the geometry block (+0x0c) of an active handle's indexed shape, or NULL. */
#include <psz_engine_ext.h>

ColShapeGeom *ColTable_GetShapeGeom(ColSlot *col_table, u32 handle, s32 shape_idx)
{
    ColShape *shape = ColTable_GetActiveShape(col_table, handle, shape_idx);

    if (shape)
        return &shape->geom;
    return 0;
}
