// FUN_0204e410 - readable. matched: src/arm9/FUN_0204e410.c
/* Send a revive player event to a living party member. */
#include <psz_stage_v3.h>

void BattleParty_TriggerReviveEvent(s32 member_id, void *payload)
{
    BattlePartyActorV3 *actor = PartyMgr_GetMemberActorV3(member_id);
    if (actor && !BattlePartyActor_IsDeadV3(actor))
        PlayerEvent_SendV3(member_id, BATTLE_EVENT_REVIVE_ID, payload, BATTLE_EVENT_REVIVE_ID, 0);
}
