// FUN_0203de2c - readable. matched: src/arm9/FUN_0203de2c.c
/* Tear down a despawning player actor: stop active effects, unregister collision, reset camera, unequip gear, and free visuals. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

void Player_TeardownOnDespawn(G9DespawnPlayerActor *actor)
{
    s32 col_handle, slot_idx;
    if (actor->action_state == G9_PLAYER_STATE_DESPAWN_HUD)
        G9PartyHud_NotifyDespawn(actor, actor->hud_slot_idx);
    actor->state_timer = 0;
    actor->pending_slot = -1;
    if (actor->shadow_fx) {
        G9Effect_Stop(actor->shadow_fx);
        actor->shadow_fx = 0;
    }
    actor->CleanupVirtual();
    if (actor->aura_fx) {
        G9Effect_Stop(actor->aura_fx);
        actor->aura_fx = 0;
    }
    G9Player_ClearSubState(actor);
    G9FxMgr_RemoveByOwner(G9FxMgr_GetInstance(), actor->actor_id);
    col_handle = actor->col_handle;
    if (col_handle != -1) {
        G9ColMgr_Unregister(G9ColMgr_GetInstance(), col_handle);
        actor->col_handle = -1;
    }
    for (slot_idx = 0; slot_idx < G9_PLAYER_SUB_FX_SLOTS; slot_idx++) {
        if (actor->sub_effects[slot_idx]) {
            G9PlayerSubFx_Release(actor->sub_effects[slot_idx]);
            actor->sub_effects[slot_idx] = 0;
        }
    }
    if (g_G9ModelMgrPtr) {
        G9SceneCamMgr *cam_mgr = G9_AS_SCENE_CAM_MGR(g_G9ModelMgrPtr);
        void *active_cam = cam_mgr->cameras[cam_mgr->active_cam_idx];
        if (active_cam)
            G9_CAM_CALL_RESET20(active_cam);
    }
    G9Player_ResetWeaponSlot(actor, 0);
    G9Player_ReleaseArmor(actor);
    actor->teardown_flags |= G9_PLAYER_TEARDOWN_FLAG_A;
    actor->action_flags |= G9_PLAYER_FLAG_HIDE_A;
    actor->action_flags |= G9_PLAYER_FLAG_HIDE_B;
    actor->action_flags |= G9_PLAYER_TEARDOWN_BIT_B;
    actor->action_flags &= ~G9_PLAYER_TEARDOWN_CLEAR_C;
    G9Player_ClearVisuals(actor);
    if (g_G9CharResMgrPtr)
        G9CharRes_FreeSlot(g_G9CharResMgrPtr, actor->res_slot_idx);
}

#ifdef __cplusplus
}
#endif
