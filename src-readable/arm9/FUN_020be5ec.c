// FUN_020be5ec - readable. matched: src/arm9/FUN_020be5ec.c
/* Return the user tag word (+0x08) for a collision slot whose payload pointer is non-NULL, else 0. */
#include <psz_engine_ext.h>

u32 ColTable_GetSlotTag(ColSlot *col_table, u32 handle)
{
    ColSlot *slot = ColTable_LookupSlot(col_table, handle);
    s32 is_empty;

    if (slot) {
        is_empty = !slot->payload;
        if (is_empty == 0)
            return slot->tag;
    }
    return 0;
}
