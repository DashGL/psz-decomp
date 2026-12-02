// FUN_02098574 - readable. matched: src/arm9/FUN_02098574.c
/* Compute the approach time ratio from the actor's position to a target given a velocity vector. */
#include <psz_net_ext.h>

s32 NpcActorRef_CalcApproachRatio(NpcActorRef *actor_ref, const VecFx32 *target_pos, const VecFx32 *vel_vec)
{
    NpcPartyActor *actor = PartyMgr_GetMemberActor(actor_ref->actor_slot);

    if (actor) {
        VecFx32 delta_pos;
        VecFx32 actor_pos;

        vec3_copy(&actor_pos, &actor->pos);
        Vec3_Sub(&delta_pos, target_pos, &actor_pos);
        {
            fx32 dist_mag = VEC_Mag(&delta_pos);
            fx32 vel_mag = VEC_Mag(vel_vec);
            s32 actor_speed = PlayerActor_GetEffectiveSpeed(actor);

            return TechMath_DivInt(dist_mag, actor_speed + vel_mag);
        }
    }
    return -1;
}
