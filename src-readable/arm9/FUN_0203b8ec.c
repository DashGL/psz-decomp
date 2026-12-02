// FUN_0203b8ec - readable. matched: src/arm9/FUN_0203b8ec.c
/* Sample the player model's hand joint world position and play an action sound at that point. */
#include <psz_stage_ext.h>

s32 PlayerActor_PlayHandSound(PlayerActorExt *actor, void *sound_id, void *sound_arg)
{
    PlayerJointMtx joint_mtx;
    PlayerJointAux joint_aux;
    VecFx32 hand_pos;
    void *model_ctrl = actor->model_ctrl;
    if (model_ctrl) {
        if (StageExt_ModelGetJointMtx(model_ctrl, PLAYER_MODEL_JOINT_HAND, &joint_mtx, &joint_aux) == 1) {
            hand_pos.x = joint_mtx.words[9];
            hand_pos.y = joint_mtx.words[10];
            hand_pos.z = joint_mtx.words[11];
            return StageExt_PlayerPlaySoundAtPos(actor, sound_id, &hand_pos, sound_arg);
        }
    }
    return 0;
}
