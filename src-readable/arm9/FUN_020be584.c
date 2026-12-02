// FUN_020be584 - readable. matched: src/arm9/FUN_020be584.c
/* Return the indexed collision shape pointer for an active handle, forwarding to ColTable_GetActiveShape. */
#include <psz_engine_ext.h>

ColShape *ColTable_GetShapePtr(ColSlot *col_table, u32 handle, s32 shape_idx)
{
    return ColTable_GetActiveShape(col_table, handle, shape_idx);
}
