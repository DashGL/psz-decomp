// FUN_0204fb2c - readable. matched: src/arm9/FUN_0204fb2c.c
/* Bind a Mag holder to its owner and item entry and spawn its render effect nodes. */
#include <psz_stage_v3.h>

void MagHolder_Init(MagHolderV3 *holder, u32 owner_id, const void *item_entry)
{
    holder->owner_id = owner_id;
    BattleItemEntry_CopyV3(holder->item_entry, item_entry);
    if (BattleItemKey_HasSubCategoryV3(holder->item_entry, BATTLE_ITEM_SUB_MAG))
        holder->primary_render = FxEmitter_ForwardCreateV3(AuraFxMgr_GetInstanceV3(), owner_id, item_entry, MAG_RENDER_MODE_SPECIAL);
    else {
        if (BattleItemKey_HasSubCategoryV3(holder->item_entry, BATTLE_ITEM_SUB_DUAL_A)
            || BattleItemKey_HasSubCategoryV3(holder->item_entry, BATTLE_ITEM_SUB_DUAL_B))
            holder->secondary_render = FxEmitter_ForwardCreateV3(AuraFxMgr_GetInstanceV3(), owner_id, item_entry, MAG_RENDER_MODE_SECONDARY);
        holder->primary_render = FxEmitter_ForwardCreateV3(AuraFxMgr_GetInstanceV3(), owner_id, item_entry, MAG_RENDER_MODE_PRIMARY);
    }
    holder->audio_handle = STAGE_V3_HANDLE_NONE;
    if (!holder->primary_render && !BattleItemKey_HasSubCategoryV3(item_entry, BATTLE_ITEM_SUB_MAG))
        holder->audio_started = 1;
}
