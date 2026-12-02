// FUN_02099cd0 - readable. matched: src/arm9/FUN_02099cd0.c
/* Fill an NPC action slot descriptor from static columns and resolve its weight from the grid table. */
#include <psz_ui_v5.h>

s32 NpcTable_BuildActionSlot(NpcDataTable *table, NpcActionSlotOut *out_slot, s32 preset_idx, s32 action_idx)
{
    if (preset_idx >= 0 && preset_idx < NPC_TABLE_PRESET_COUNT && action_idx >= 0 && action_idx < NPC_TABLE_ACTION_SLOTS) {
        out_slot->grid_row = g_NpcActionCol0[action_idx * 4];
        out_slot->param_a = g_NpcActionCol1[action_idx * 4];
        out_slot->param_b = g_NpcActionCol2[action_idx * 4];
        out_slot->weight = g_NpcActionCol3[action_idx * 4];
        if (out_slot->grid_row != NPC_TABLE_ACTION_NONE)
            out_slot->weight = NpcTable_GetGridCell(table, preset_idx, out_slot->grid_row)->weight;
        return 1;
    }
    return 0;
}
