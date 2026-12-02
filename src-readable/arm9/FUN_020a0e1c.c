// FUN_020a0e1c - readable. matched: src/arm9/FUN_020a0e1c.c
/* Recompute item bag capacity from five milestone flags and expand the active inventory limit if grown. */
#include <psz_ui_v6.h>

void ItemBag_SyncCapacityFromMilestones(void)
{
    PlayerBagCtrl *bag_ctrl = &UiV6_GetPlayerSession()->bag_ctrl;
    u8 *milestone_bits;
    s32 prev_cap;
    s32 target_cap;
    s32 entry_idx = 0;
    PlayerSessionObj *session = UiV6_GetPlayerSession();

    prev_cap = bag_ctrl->capacity;
    target_cap = ITEM_BAG_BASE_CAPACITY;
    milestone_bits = UiV6_PlayRecordBase(UiV6_GetPlayerSaveBlock(UiV6_GetPlayerSession()));
    milestone_bits += PLAY_RECORD_MILESTONE_OFF;
    for (entry_idx = 0; entry_idx < ITEM_BAG_MILESTONE_COUNT; entry_idx++) {
        if (UiV6_CheckMilestoneBit(g_BagMilestoneTable[entry_idx].flag_id, milestone_bits))
            target_cap += g_BagMilestoneTable[entry_idx].capacity_delta;
    }
    if (prev_cap < target_cap)
        UiV6_BagExpandCapacity(bag_ctrl, target_cap - prev_cap);
    if (session->bag_cap < target_cap) {
        s16 clamped_cap = UIV6_TO_S16(target_cap);
        if (clamped_cap >= 0 && clamped_cap <= session->bag_max_cap)
            session->bag_cap = clamped_cap;
    }
}
