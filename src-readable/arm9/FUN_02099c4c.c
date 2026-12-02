// FUN_02099c4c - readable. matched: src/arm9/FUN_02099c4c.c
/* Reset an item descriptor and populate it from the NPC data table's per-preset weapon entry array. */
#include <psz_ui_v5.h>

s32 NpcTable_CopyWeaponEntry(NpcDataTable *table, void *out_item, s32 preset_idx, u32 slot_idx)
{
    if (!table->weapon_cells)
        return 0;
    if (preset_idx >= 0 && preset_idx < NPC_TABLE_PRESET_COUNT && slot_idx < NPC_TABLE_WEAPON_SLOTS) {
        ItemDesc_Reset(out_item);
        ItemDesc_CopyFromRaw(out_item, &table->weapon_cells[NPC_TABLE_PRESET_COUNT * preset_idx + 1 + slot_idx]);
        return 1;
    }
    return 0;
}
