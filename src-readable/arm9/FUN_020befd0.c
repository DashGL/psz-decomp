// FUN_020befd0 - readable. matched: src/arm9/FUN_020befd0.c
/* Mark an inactive collision slot active and insert it into its assigned bucket list. */
#include <psz_engine_ext.h>

void ColTable_ActivateSlot(ColSlot *col_table, ColSlot *slot)
{
    s32 is_active = EXT_ENUM_BOOL(slot->active);

    if (EXT_ENUM_IS_FALSE(is_active)) {
        slot->active = 1;
        ColTable_LinkSlot(col_table, slot->list_id, slot);
    }
}
