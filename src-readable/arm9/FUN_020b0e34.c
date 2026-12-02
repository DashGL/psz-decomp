// FUN_020b0e34 - readable. matched: src/arm9/FUN_020b0e34.c
/* Apply a projectile hit action to an eligible spatial target and spawn a fallback ground FX when unblocked. */
#include <psz_ui_v6.h>

void StageProjFx_ApplyHitAndSpawnFx(StageProjFxObj *proj, SpatialHitEntry *entry, s32 action_id)
{
    s32 hit_pos[3];
    VecFx32 fx_pos;
    StageFxSpawnDesc fx_desc;

    if (entry && UiV6_ProjCheckHitTarget(proj, entry->target_id) == 1) {
        s32 target_id = entry->target_id;
        s32 hit_val = entry->hit_value;

        UiV6_ShapeGetCenter2D(entry->pos_shape, hit_pos);
        UiV6_ActorApplyHitAction(proj->owner_id, action_id, target_id, hit_val, 0);
        if (!UiV6_ActorIsHitBlocked(target_id)) {
            UiV6_StageFxDescInit(&fx_desc);
            fx_pos.x = hit_pos[0];
            fx_pos.y = STAGE_PROJ_FALLBACK_FX_Y;
            fx_pos.z = hit_pos[1];
            fx_desc.pos = fx_pos;
            fx_desc.flag_17 = 1;
            fx_desc.param_18 = STAGE_PROJ_FALLBACK_FX_PARAM;
            fx_desc.param_19 = -1;
            fx_desc.fx_id = STAGE_PROJ_FALLBACK_FX_ID;
            fx_desc.owner_id = proj->owner_id;
            UiV6_StageFxSpawnFromDesc(&fx_desc, 0, 0);
        }
    }
}
