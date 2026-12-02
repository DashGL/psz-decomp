// FUN_020beff8 - readable. matched: src/arm9/FUN_020beff8.c
/* Clear a collision slot's active flag and unlink it from its bucket list when currently active. */
#include <psz_engine_ext.h>

void ColTable_DeactivateSlot(ColSlot *col_table, ColSlot *slot)
{
    u32 is_active = slot->active != 0;

    if (is_active) {
        slot->active = 0;
        ColTable_UnlinkSlot(col_table, slot);
    }
}
