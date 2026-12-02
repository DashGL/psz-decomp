// FUN_0207dc7c - readable. matched: src/arm9/FUN_0207dc7c.c
/* Update an animated hazard effect: randomize initial animation phase once and subtract per-tick scale delta. */
#include <psz_game_v6.h>

s32 HazardAnim_Update(G6HazardAnimEffect *hazard)
{
    s32 update_res = EffectBase_Update(hazard);
    void *actor_node;
    void *anim_slot;
    VecFx32 cur_scale;

    if (!update_res) {
        if (!hazard->initialized && G6_VOL_LOAD_PTR(hazard->actor_node)) {
            actor_node = hazard->actor_node;
            if (actor_node) {
                anim_slot = EntitySlot_Resolve(actor_node, 3);
                if (anim_slot) {
                    s32 jitter = HazardRng_NextRange(g_HazardRngState, 16);
                    EntitySlot_SetCounter(anim_slot, (hazard->phase_base << G6_FX32_SHIFT) + jitter);
                    EntitySlot_StartAnim(anim_slot);
                }
                if (hazard->has_callback) {
                    HazardActor_SetCallback(actor_node, HazardAnim_OnTrigger);
                    HazardActor_SetUserData(actor_node, hazard);
                }
                hazard->initialized = 1;
            }
        }
        if (EffectBase_IsActive(hazard)) {
            cur_scale = hazard->scale;
            cur_scale.x -= hazard->step_delta.x;
            cur_scale.y -= hazard->step_delta.y;
            cur_scale.z -= hazard->step_delta.z;
            hazard->scale = cur_scale;
        }
    }
    return update_res;
}
