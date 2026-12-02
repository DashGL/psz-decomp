// FUN_02038700 - readable. matched: src/arm9/FUN_02038700.c
// Attaches the fallback 99_always.narc animation to slot 0 with optional blend frames and speed.

#include <psz_player.h>

extern void *g_ResMgr;

int PlayerBase_PlayAlwaysAnim(PlayerActor *actor, int speed, int blend_frames) {
    void *res_mgr = g_ResMgr;
    PlayerModel3D *mdl = actor->model;
    if (mdl && res_mgr) {
        PlayerAnimSlotCtrl *ctrl = Model3D_GetAnimSlot(mdl, 0);
        if (ctrl)
            AnimCtrl_SetBlendFrames(ctrl, blend_frames);
        ResMgr_AttachAnimByHandle(res_mgr, actor->model, actor->always_anim_handle);
        Model3D_SetAnimSpeed(actor->model, 0, speed);
        return 1;
    }
    return 0;
}
