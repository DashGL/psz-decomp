// FUN_020ac2b4 - readable. matched: src/arm9/FUN_020ac2b4.c
/* Update root-motion collision gating during animations or restore safe ground position when out of bounds. */
#include <psz_ui_v7.h>

void PlayerActor_UpdateRootMotion(PlayerRootMotionActor *actor)
{
    s32 root_mtx[12];
    s32 root_rot[9];
    void *cam_ctrl = g_StageCamCtrlUnk;

    if (!actor->anim_ctrl || !cam_ctrl)
        return;
    if (AnimCtrl_HasRootTrack(actor->anim_ctrl, 0)) {
        if (AnimCtrl_SampleRootMtx(actor->anim_ctrl, 0, root_mtx, root_rot) == 1) {
            VecFx32 probe_pos;
            UiV7_Vec3Set(&probe_pos, root_mtx[9], actor->position.y, root_mtx[11]);
            if (!StageCol_TestGroundPoint(&probe_pos, PLAYER_ROOT_PROBE_STEP)) {
                if (actor->action_state == PLAYER_ROOT_ALT_STATE &&
                    AnimCtrl_GetCurFrame(actor->anim_ctrl, 0) < PLAYER_ROOT_ALT_FRAME_MAX)
                    actor->anim_ctrl->flags &= ~4;
                else
                    actor->anim_ctrl->flags |= 4;
            }
        } else
            actor->anim_ctrl->flags &= ~4;
    } else {
        actor->anim_ctrl->flags &= ~4;
        if (!PlayerActor_IsAirborne(actor)) {
            VecFx32 prev_pos;
            UiV7_Vec3Set(&prev_pos, actor->prev_position.x, actor->prev_position.y, actor->prev_position.z);
            if (!StageCol_TestGroundPoint(&prev_pos, PLAYER_ROOT_PROBE_STEP))
                Vec3_CopyRaw(&actor->position, &actor->safe_position);
            else
                Vec3_CopyRaw(&actor->position, &actor->prev_position);
        }
    }
}
