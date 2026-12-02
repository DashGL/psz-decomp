// FUN_020c242c - readable. matched: src/arm9/FUN_020c242c.c
/* Clear the slot entry at slot_idx and return the base pointer offset by slot_idx words. */
#include <psz_engine_ext.h>

void *SpriteSlot_ClearEntry(SpriteSlotTable *table, u32 slot_idx)
{
    table->entries[slot_idx] = 0;
    return EXT_SLOT_TABLE_AT(table, slot_idx);
}
