// FUN_0203af64 - readable. matched: src/arm9/FUN_0203af64.c
/* Fire scheduled animation step callbacks as frames pass and invoke the completion callback. */
#include <psz_stage_v5.h>

void PlayerActor_TickAnimCallbacksV5(PlayerActorV5 *actor)
{
    PlayerAnimPartV5 *anim_part = PlayerActor_GetAnimPartV5(actor, actor->cur_anim_idx);
    s32 cur_frame;
    s32 step_idx;

    if (anim_part && actor->model) {
        cur_frame = Model3D_GetAnimFrameV5(actor->model, 0);
        step_idx = actor->step_idx;
        if (step_idx < PLAYER_V5_STEP_CB_COUNT
            && cur_frame >= PLAYER_V5_FRAME_FX32(anim_part->step_frames[step_idx])) {
            PlayerStepCbV5 step_cb = actor->step_cbs[step_idx];
            if (step_cb) {
                step_cb(actor, 0);
                step_idx = actor->step_idx;
                actor->step_cbs[step_idx] = 0;
                PLAYER_V5_INC_S8(actor->step_idx);
            }
        }
    }
    if (actor->anim_delay >= 0) {
        PlayerDoneCbV5 done_cb = actor->done_cb;
        if (done_cb) {
            done_cb(actor);
            actor->done_cb = 0;
        }
    }
}
