// FUN_02098558 - readable. matched: src/arm9/FUN_02098558.c
/* Resolve the party member actor pointer only when its member state equals player category 3. */
#include <psz_net_ext.h>

NpcPartyActor *NpcActorRef_GetPlayerActor(NpcActorRef *actor_ref)
{
    if (PartyMgr_GetMemberState(actor_ref->actor_slot) == NPC_ACTOR_CATEGORY_PLAYER)
        return PartyMgr_GetMemberActor(actor_ref->actor_slot);
    return 0;
}
