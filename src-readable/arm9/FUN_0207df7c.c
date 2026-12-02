// FUN_0207df7c - readable. matched: src/arm9/FUN_0207df7c.c
/* Update a rising spike hazard effect: bind its callback once, animate five rise steps, then decay lifetime. */
#include <psz_game_v6.h>

s32 HazardSpike_Update(G6HazardEffect *hazard)
{
    s32 update_res = EffectBase_Update(hazard);

    if (!update_res) {
        if (!hazard->phase_or_init && G6_VOL_LOAD_PTR(hazard->actor_node)) {
            void *actor_node = hazard->actor_node;
            if (actor_node) {
                if (hazard->cb_enabled) {
                    HazardActor_SetCallback(actor_node, HazardSpike_OnTrigger);
                    HazardActor_SetUserData(actor_node, hazard);
                }
                hazard->phase_or_init = 1;
            }
        }
        if (EffectBase_IsActive(hazard)) {
            hazard->hazard_flags &= ~1u;
            if (hazard->rise_idx_or_flag < G6_HAZARD_SPIKE_RISE_STEPS) {
                G6Mat33S32 orient_copy = hazard->orient_mtx;
                s32 offset_y = (G6_HAZARD_SPIKE_RISE_STEPS - hazard->rise_idx_or_flag) * G6_HAZARD_SPIKE_STEP_Y;
                VecFx32 out_pos;
                VecFx32 local_off;

                local_off.x = 0;
                local_off.y = offset_y;
                local_off.z = 0;
                Math_TransformOffsetVec(&out_pos, &hazard->base_pos, &orient_copy, &local_off);
                hazard->world_pos = out_pos;
                hazard->rise_idx_or_flag++;
            } else {
                s32 rem_frames;
                hazard->world_pos = hazard->base_pos;
                rem_frames = hazard->remain_frames - hazard->step_or_init;
                if (rem_frames < 0)
                    rem_frames = 0;
                hazard->remain_frames = rem_frames;
            }
        }
    }
    return update_res;
}
