// FUN_0209803c - readable. matched: src/arm9/FUN_0209803c.c
/* Forward a command message to the actor bound to the specified NPC party slot. */
#include <psz_ui_v5.h>

s32 NpcPartyAi_DispatchMemberCmd(NpcPartyAiMgr *mgr, s32 slot_idx, u32 cmd_id, void *payload)
{
    s32 status = NPC_PARTY_RESULT_NONE;

    if (slot_idx >= 0 && slot_idx < NPC_PARTY_SLOT_COUNT) {
        NpcActorSlot *slot = mgr->actor_slots[slot_idx];
        if (slot)
            status = ActorCmd_SendMemberMsg(slot->actor_id, cmd_id, payload);
    }
    return status;
}
