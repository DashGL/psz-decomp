// FUN_020be4d8 - readable. matched: src/arm9/FUN_020be4d8.c
/* Return 1 if the collision handle resolves to a slot whose active flag is non-zero, else 0. */
#include <psz_engine_ext.h>

s32 ColTable_IsHandleActive(ColSlot *col_table, u32 handle)
{
    ColSlot *slot = ColTable_LookupSlot(col_table, handle);

    if (slot) {
        if (EXT_ENUM_NONZERO(slot->active))
            return 1;
    }
    return 0;
}
