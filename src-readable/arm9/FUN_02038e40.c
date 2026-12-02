// FUN_02038e40 - readable. matched: src/arm9/FUN_02038e40.c
// Updates a player's pending motion-bank mount, 3D model transform, drop-shadow position, and floor history.

#include <psz_player.h>

extern PlayerManager *g_PlayerManager;
extern void *g_ResMgr;
extern void *g_SceneCollisionMgr;

void PlayerBase_UpdateAnimAndPos(PlayerActor *actor) {
    VecFx32 floor_probe;
    VecFx32 shadow_render;
    VecFx32 shadow_world;
    PlayerModel3D *mdl = actor->model;
    if (mdl) {
        switch (actor->anim_load_state) {
        case PLAYER_ANIM_LOAD_LOADING: {
            PlayerManager *mgr = g_PlayerManager;
            if (mgr && PlayerManager_IsAnimSlotMounted(mgr, actor->slot_index)) {
                void *res_mgr = g_ResMgr;
                if (res_mgr && actor->res_handles) {
                    actor->anim_load_state = PLAYER_ANIM_LOAD_READY;
                    ResMgr_AttachAnimByHandle(res_mgr, actor->model, actor->res_handles->anim_ids[0]);
                    Model3D_SetAnimSpeed(actor->model, 0, actor->anim_speed);
                    actor->anim_index = 0;
                }
            }
            break;
        }
        case PLAYER_ANIM_LOAD_HOLDING:
            if (actor->anim_hold_timer > 0) {
                if (Model3D_IsAnimFinished(mdl, 0))
                    actor->anim_load_state = PLAYER_ANIM_LOAD_READY;
            } else {
                if (!actor->anim_hold_timer)
                    Model3D_SetAnimSpeed(mdl, 0, actor->anim_speed);
                else
                    Model3D_SetAnimSpeed(mdl, 0, 0);
                actor->anim_hold_timer++;
            }
            break;
        case PLAYER_ANIM_LOAD_HIDDEN:
            mdl->draw_flags &= ~MODEL_DRAW_VISIBLE;
            break;
        }
        PlayerBase_SetPos(actor->model, actor->pos.x, actor->pos.y, actor->pos.z);
        PlayerModel_SetYaw(actor->model, actor->yaw);
    }
    if (actor->shadow_fx && actor->model) {
        if (actor->model->use_render_pos) {
            shadow_render.x = actor->render_pos.x;
            shadow_render.y = SHADOW_GROUND_OFFSET_Y;
            shadow_render.z = actor->render_pos.z;
            actor->shadow_fx->pos = shadow_render;
        } else {
            shadow_world.x = actor->pos.x;
            shadow_world.y = SHADOW_GROUND_OFFSET_Y;
            shadow_world.z = actor->pos.z;
            actor->shadow_fx->pos = shadow_world;
        }
    }
    if (g_SceneCollisionMgr) {
        fx32 pz = actor->pos.z;
        fx32 py = actor->pos.y;
        fx32 px = actor->pos.x;
        floor_probe.x = px;
        floor_probe.y = py;
        floor_probe.z = pz;
        if (SceneCol_QueryFloor(&floor_probe, 256))
            VecFx32_Assign(&actor->prev_pos, &actor->pos);
    } else
        VecFx32_Assign(&actor->prev_pos, &actor->pos);
}
