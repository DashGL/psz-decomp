// FUN_02097820 - readable. matched: src/arm9/FUN_02097820.c
/* Roll a 0..99 weighted selection over a 7-entry NPC action weight row and return the chosen ID. */
#include <psz_ui_v4.h>

s32 NpcActionCtrl_PickWeightedAction(NpcActionCtrl *ctrl)
{
    NpcWeightEntry *weight_row = NpcDataTable_GetWeightRow(NpcDataTable_GetInstance(), ctrl->slot_id, ctrl->table_row, ctrl->table_col);
    s32 roll = Rng_NextMod(NPC_ROLL_PERCENT_MAX);
    s32 entry_idx = NPC_WEIGHT_LAST_IDX;

    while (entry_idx > 0 && roll >= weight_row[entry_idx].weight) {
        roll -= weight_row[entry_idx].weight;
        --entry_idx;
    }
    return weight_row[entry_idx].action_id;
}
