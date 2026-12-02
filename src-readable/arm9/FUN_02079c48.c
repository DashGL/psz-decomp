// FUN_02079c48 - readable. matched: src/arm9/FUN_02079c48.c
/* Return whether every active party member slot bit is set in the quest ready bitmask. */
#include <psz_gameplay_v4.h>

s32 QuestReady_AreAllMembersSet(QuestReadyState *ready_state)
{
    u32 required_mask = 0;
    u32 current_mask = *ready_state->ready_mask_ptr;
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < QUEST_PARTY_SLOTS; slot_idx++) {
        if (GP4_IS_ACTIVE_PARTY_STATUS(PartyMgr_GetMemberStatus(slot_idx)))
            required_mask |= 1u << slot_idx;
    }
    return required_mask == (required_mask & current_mask);
}
