// FUN_0209854c - readable. matched: src/arm9/FUN_0209854c.c
/* Resolve the party member actor pointer referenced by an NpcActorRef slot index. */
#include <psz_net_ext.h>

NpcPartyActor *NpcActorRef_GetActor(NpcActorRef *actor_ref)
{
    return PartyMgr_GetMemberActor(actor_ref->actor_slot);
}
