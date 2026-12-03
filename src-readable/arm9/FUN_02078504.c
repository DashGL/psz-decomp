// FUN_02078504 - readable. matched: src/arm9/FUN_02078504.c
/* Claim a pending mission reward: grant capped meseta and reward items, mark completion bit, and clear pending state. */
#include "psz_game_v8.h"

int Mission_ClaimReward(void)
{
    G8MissionPendingSlot *pending_slot;
    G8MissionRow *row;
    G8MissionProfileView *prof;
    if (!G8_ENUM_BOOL(G8_AS_MISSION_PROFILE(G8ActionMgr_GetLocalSlot(G8ActionMgr_Get()))->pending.mission_id >= 0))
        return 0;
    pending_slot = &G8_AS_MISSION_PROFILE(G8ActionMgr_GetLocalSlot(G8ActionMgr_Get()))->pending;
    row = G8MissionDB_FindRow(G8StageFlow_GetInstance(), pending_slot->mission_id, pending_slot->area_mode);
    if (!row)
        return 0;
    prof = G8_AS_MISSION_PROFILE(G8ActionMgr_GetLocalSlot(G8ActionMgr_Get()));
    {
        G8MissionRewardDesc *reward_desc = G8MissionRow_GetReward(row, pending_slot->difficulty);
        G8MissionRewardItem *reward_items;
        int bit_id;
        if (reward_desc->meseta_reward) {
            prof->meseta += reward_desc->meseta_reward;
            if (prof->meseta > G8_MAX_MESETA)
                prof->meseta = G8_MAX_MESETA;
        }
        reward_items = reward_desc->items;
        if (reward_items) {
            u32 reward_count = reward_desc->item_count;
            u32 idx;
            for (idx = 0; idx < reward_count; idx++) {
                G8PickupItem16 item_copy, unpacked;
                G8RewardItem_Unpack(&unpacked, &reward_items[idx]);
                item_copy = unpacked;
                G8Inventory_AddItem(G8ActionMgr_Get()->entry_table, &item_copy, 0);
            }
        }
        bit_id = row->clear_bit_id;
        if (G8MissionBits_CanSet(prof->completed_bits, bit_id))
            prof->completed_bits[bit_id / 32] |= 1u << (bit_id % 32);
        G8MissionPending_Clear(&prof->pending);
        prof->pending.active_flag = 0;
        g_G8MissionClearBanner[0] = 0;
        G8MissionPending_Clear(g_G8DifficultyTable);
        return 1;
    }
}
