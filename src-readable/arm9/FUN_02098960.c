// FUN_02098960 - readable. matched: src/arm9/FUN_02098960.c
/* Snap the actor's current, target, and desired yaw toward a world position, then dispatch an action. */
#include <psz_net_ext.h>

void NpcActorRef_FaceAndDispatch(NpcActorRef *actor_ref, void *action_arg, const VecFx32 *target_pos, s32 param_val)
{
    NpcPartyActor *actor = PartyMgr_GetMemberActor(actor_ref->actor_slot);

    if (actor) {
        VecFx32 delta_pos;
        VecFx32 actor_pos;
        s16 facing_yaw;

        vec3_copy(&actor_pos, &actor->pos);
        Vec3_Sub(&delta_pos, target_pos, &actor_pos);
        facing_yaw = FX_Atan2Idx(delta_pos.x, delta_pos.z);
        actor->yaw_desired = facing_yaw;
        actor->yaw_cur = facing_yaw;
        actor->yaw_target = facing_yaw;
    }
    NpcActorRef_DispatchAction(actor_ref, action_arg, param_val, 0);
}
