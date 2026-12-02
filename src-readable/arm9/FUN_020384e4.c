// FUN_020384e4 - readable. matched: src/arm9/FUN_020384e4.c
/* Start a player actor animation from the active animation table with optional blend and delay. */
#include <psz_stage_v5.h>

s32 PlayerActor_PlayAnimV5(PlayerActorV5 *actor, s32 anim_idx, u32 speed, u32 delay, s32 blend_mode)
{
    void *zone_mgr = g_StageZoneMgrV5;
    PlayerModel3DV5 *model = actor->model;

    if (model
        && zone_mgr
        && actor->anim_tbl
        && anim_idx >= 0
        && anim_idx < PLAYER_V5_ANIM_COUNT
        && (actor->action_state - PLAYER_V5_STATE_MOVE_MIN) <= PLAYER_V5_STATE_MOVE_SPAN) {
        PlayerAnimCtrlV5 *ctrl = Model3D_GetAnimCtrlV5(model, 0);
        if (ctrl) {
            if (blend_mode > 0) {
                ctrl->flags |= PLAYER_V5_ANIM_FLAG_BLEND;
                ctrl->blend_word = (ctrl->blend_word & PLAYER_V5_ANIM_BLEND_MASK) | PLAYER_V5_ANIM_BLEND_BIT;
            } else
                ctrl->flags &= ~PLAYER_V5_ANIM_FLAG_BLEND;
        }
        StageZoneMgr_BindAnimV5(zone_mgr, actor->model, actor->anim_tbl->anim_ids[anim_idx], STAGE_V5_U16_NONE);
        if (!delay) {
            Model3D_SetAnimSpeedV5(actor->model, 0, speed);
            actor->anim_delay = 0;
        } else {
            Model3D_SetAnimSpeedV5(actor->model, 0, 0);
            actor->anim_delay = 0u - delay;
        }
        actor->cur_anim_idx = anim_idx;
        actor->action_state = PLAYER_V5_STATE_ACTION;
        return 1;
    }
    return 0;
}
