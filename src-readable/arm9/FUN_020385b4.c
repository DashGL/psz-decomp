// FUN_020385b4 - readable. matched: src/arm9/FUN_020385b4.c
// Plays an indexed animation from the actor's mounted motion bank with optional blend frames and speed.

#include <psz_player.h>

extern void *g_ResMgr;

int PlayerBase_PlayBankAnim(PlayerActor *actor, int anim_idx, u32 speed, int blend_frames) {
    void *res_mgr = g_ResMgr;
    PlayerModel3D *mdl = actor->model;
    if (mdl && res_mgr && actor->res_handles && anim_idx >= 0 && anim_idx < PLAYER_ANIM_COUNT &&
        (actor->anim_load_state - PLAYER_ANIM_LOAD_READY) <= 1u) {
        PlayerAnimSlotCtrl *ctrl = Model3D_GetAnimSlot(mdl, 0);
        if (ctrl)
            AnimCtrl_SetBlendFrames(ctrl, blend_frames);
        ResMgr_AttachAnimByHandle(res_mgr, actor->model, actor->res_handles->anim_ids[anim_idx]);
        Model3D_SetAnimSpeed(actor->model, 0, speed);
        actor->anim_index = anim_idx;
        actor->anim_load_state = PLAYER_ANIM_LOAD_READY;
        return 1;
    }
    return 0;
}
