// FUN_020989b4 - readable. matched: src/arm9/FUN_020989b4.c
/* Update the actor's target yaw toward a world position and dispatch the default turn action key. */
#include <psz_net_ext.h>

extern const NpcDispatchKey2 g_NpcTurnDispatchKey;

void NpcActorRef_TurnAndDispatch(NpcActorRef *actor_ref, const VecFx32 *target_pos)
{
    NpcDispatchKey2 dispatch_key = g_NpcTurnDispatchKey;
    NpcPartyActor *actor = PartyMgr_GetMemberActor(actor_ref->actor_slot);

    if (actor) {
        VecFx32 delta_pos;
        VecFx32 actor_pos;

        vec3_copy(&actor_pos, &actor->pos);
        Vec3_Sub(&delta_pos, target_pos, &actor_pos);
        actor->yaw_target = FX_Atan2Idx(delta_pos.x, delta_pos.z);
    }
    NpcActorRef_DispatchAction(actor_ref, &dispatch_key, -1, 0);
}
