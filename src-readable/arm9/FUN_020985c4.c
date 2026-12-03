// FUN_020985c4 - readable. matched: src/arm9/FUN_020985c4.c
/* Compute a valid lateral evasion vector and clear step count away from a threat position for an NPC. */
#include <psz_ui_v7.h>

s32 NpcAi_ComputeEvadeOffset(s32 *npc_id_ptr, VecFx32 *out_offset, s32 *out_steps, VecFx32 *threat_pos, s32 steer_yaw, s32 min_dist)
{
    VecFx32 rel_vec;
    VecFx32 step_vec;
    VecFx32 actor_pos;
    UIV7_VOLATILE_S32_DECL(dist_val);
    UIV7_VOLATILE_S32_PTR(dist_ptr, dist_val);
    NpcActorState *actor_ptr = UIV7_AS_PTR(NpcActorState, FieldActor_FindById(*npc_id_ptr));

    if (actor_ptr) {
        s32 step_units;

        UiV7_Vec3Copy(&actor_pos, &actor_ptr->position);
        Vec3_SubRaw(&rel_vec, threat_pos, &actor_pos);
        dist_val = UiV7_VecMag(&rel_vec);
        step_units = NpcAi_FindClearStep(npc_id_ptr, threat_pos, steer_yaw);
        if (dist_val >= min_dist && step_units > 0) {
            s32 step_fx = step_units << 12;
            Vec3_ScaleByYaw(&step_vec, &step_fx, steer_yaw);
            rel_vec.x += step_vec.x;
            rel_vec.y += step_vec.y;
            rel_vec.z += step_vec.z;
            if (VEC_DotProduct(&rel_vec, &step_vec) >= 0 || *dist_ptr >= NPC_EVADE_MIN_DIST_FX) {
                *out_offset = rel_vec;
                *out_steps = step_units;
                return 1;
            }
        }
    }
    return 0;
}
