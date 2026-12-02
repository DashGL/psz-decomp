// FUN_020380d4 - readable. matched: src/arm9/FUN_020380d4.c
/* Attach a stage 3D model to a player actor, compute and apply uniform scale, and bind its texture. */
#include <psz_stage_v5.h>

void PlayerActor_AttachModelV5(PlayerActorV5 *actor)
{
    void *zone_mgr = g_StageZoneMgrV5;

    if (actor->model)
        PlayerActor_DetachModelV5(actor);
    if (zone_mgr) {
        actor->model = StageZoneMgr_CreateModelV5(zone_mgr, actor->model_slot, 2, STAGE_V5_U16_NONE);
        if (actor->model) {
            u32 scale_val;
            actor->model->render_flags &= ~PLAYER_V5_MODEL_FLAG_HIDDEN;
            actor->model_scale = PlayerActor_ComputeScaleV5(actor->appearance);
            scale_val = actor->model_scale;
            Model3D_SetScaleV5(actor->model, scale_val, scale_val, scale_val);
            StageZoneMgr_BindTexV5(zone_mgr, actor->model_slot, actor->tex_slot);
        }
    }
}
