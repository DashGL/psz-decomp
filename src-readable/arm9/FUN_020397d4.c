// FUN_020397d4 - readable. matched: src/arm9/FUN_020397d4.c
/* Per-frame update for a player entity: visibility, movement, action state machine, camera focus, and net sync. */
#define FB_USE_INLINE_BLOCK_PRAGMAS
#include "psz_arm9_final_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void PlayerObj_Update(FbPlayerFull *player)
{
    FbVec3U32 local_pos, focus_pos, tile_pos;
    int stage_info_a[5];
    FbVec3U32 warp_pos;
    int stage_info_b[5], delta_xz[2];
    FbWeaponKey4 equip_key;
    int idx, hide_weapon, target_anim, trig_idx;
    void *found_obj;

    player->camera_dist_sq = -4096;
    if (player->model) {
        FbPlayer_UpdateStatusEffects(player);
        FbPlayer_UpdateActions(player);
        if (fb_player_has_flag(player, 2) || !FbPlayer_IsVisible(player)) {
            player->model->vis_flags &= ~1u;
            if (player->weapon_model)
                FbWeaponModel_SetVisible(player->weapon_model, 0);
            if (player->shield_model)
                FbWeaponModel_SetVisible(player->shield_model, 0);
            if (player->shadow)
                player->shadow->flags |= 1;
        } else {
            player->model->vis_flags |= 1;
            hide_weapon = 1;
            FbStage_ReadInfo(stage_info_a, g_FbStageCfgPtr);
            if (!FbStageInfo_IsLobby(stage_info_a, 0)) {
                equip_key = FB_WEAPON_KEY4_LOAD(player);
                if (!FbWeaponKey_IsCategory(&equip_key, 0))
                    hide_weapon = 0;
            }
            if (!hide_weapon && player->weapon_model) {
                if (fb_player_has_flag(player, 32)) {
                    if (player->hide_countdown < 0) {
                        player->hide_countdown++;
                        if (!player->hide_countdown)
                            player->state_flags &= ~32u;
                    }
                    FbWeaponModel_SetVisible(player->weapon_model, 0);
                } else
                    FbWeaponModel_SetVisible(player->weapon_model, 1);
            }
            if (player->shadow)
                player->shadow->flags &= ~1u;
            if (player->shield_model) {
                if (fb_player_has_flag(player, 64))
                    FbWeaponModel_SetVisible(player->shield_model, 0);
                else
                    FbWeaponModel_SetVisible(player->shield_model, 1);
            }
        }

        if (!fb_player_has_flag(player, 1)) {
            trig_idx = (FB_INT(player->rot_move) >> 4) * 2;
            FbPlayer_StepMotion(player);
            player->pos.x += FB_INT(player->move_speed * FB_INT(g_FbSinCosTable[trig_idx])) >> 12;
            player->pos.z += FB_INT(player->move_speed * FB_INT(g_FbSinCosTable[trig_idx + 1])) >> 12;
            if (!FbPlayer_IsRooted(player) && player->action_state != 8) {
                player->pos.x += player->velocity.x;
                player->pos.z += player->velocity.z;
            }
            player->last_speed = player->move_speed;
            FbVec3_CopyInto(&player->last_velocity, &player->velocity);
            player->move_speed = 0;
            player->velocity.x = 0;
            player->velocity.y = 0;
            player->velocity.z = 0;
        } else {
            if (!FbPlayer_IsRooted(player) && player->action_state != 8) {
                player->pos.x += player->velocity.x;
                player->pos.z += player->velocity.z;
            }
            player->velocity.x = 0;
            player->velocity.y = 0;
            player->velocity.z = 0;
        }

        FbPlayer_ApplyCollision(player);
        if (player->action_state == 3 || player->action_state == 5 || player->action_state == 6)
            FbPlayer_UpdateCombo(player);

        switch (player->action_state) {
        case 25:
            FbPlayer_EquipWeapon(player, player->cur_weapon_key);
            player->action_state = 24;
            break;
        case 12:
            if (FbModel_IsAnimFinished(player->model, 0))
                player->state_flags &= ~256u;
            break;
        case 19:
            found_obj = FbPlayer_GetLocalPlayer();
            if (found_obj) {
                local_pos = FB_VEC3_COPY_LOCAL(found_obj);
                int dz = player->render_pos.z - local_pos.z;
                int dx = player->render_pos.x - local_pos.x;

                delta_xz[0] = dx;
                delta_xz[1] = dz;
                player->camera_dist_sq = FbVec2_LengthSq(delta_xz);
            }
            FbSound_PlaySfxB(0, 20, 0, 0, -1);
            break;
        case 24:
            FbStage_ReadInfo(stage_info_b, g_FbStageCfgPtr);
            if (!FbStageInfo_IsLobby(stage_info_b, 0))
                target_anim = FbPlayer_ResolveAnimId(player);
            else {
                if (!player->body_class)
                    target_anim = 54;
                else
                    target_anim = 55;
            }
            if (player->anim_combo_id == target_anim) {
                if (!FbWeaponKey_IsEmpty(player->next_weapon_key)) {
                    FbEquipKey_Copy(player->cur_weapon_key, player->next_weapon_key);
                    player->action_state = 25;
                    FbEquipKey_Clear(player->next_weapon_key);
                } else {
                    player->action_state = 0;
                    FbPlayer_ResetIdle(player);
                    player->state_flags &= ~32u;
                }
            } else if (FbPlayer_RequestAnim(player, target_anim) == 1) {
                player->anim_combo_id = target_anim;
                player->action_state = 23;
            }
            break;
        case 23:
            if (player->load_state != 2) {
                if (!FbWeaponKey_IsEmpty(player->next_weapon_key)) {
                    FbEquipKey_Copy(player->cur_weapon_key, player->next_weapon_key);
                    player->action_state = 25;
                    FbEquipKey_Clear(player->next_weapon_key);
                } else {
                    player->action_state = 0;
                    FbPlayer_ResetIdle(player);
                    player->state_flags &= ~32u;
                    if (fb_player_has_flag(player, 0x40000000u) && !player->cur_hp)
                        FbPlayer_NotifyDead(player, 0, 1);
                    player->state_flags &= ~0x40000000u;
                }
            }
            break;
        case 16:
            if (!FbPlayer_IsAnimPlaying(player)) {
                player->state_flags &= ~1u;
                player->state_flags &= ~256u;
                FbVec3_CopyInto(&player->pos, &player->render_pos);
                FbPlayer_ResetIdle(player);
            }
            break;
        case 20:
            if (fb_player_has_flag(player, 1) && !FbPlayer_IsAnimPlaying(player)) {
                FbModel_HideForWarp(player->model);
                FbWeaponMgr_Release(FbWeaponMgr_Get(), player->weapon_model);
                player->weapon_model = 0;
                FbPlayer_ClearSubWeapon(player, 1);
                for (idx = 0; idx < 3; idx++) {
                    if (player->attached_fx[idx]) {
                        FbFx_Release(player->attached_fx[idx]);
                        player->attached_fx[idx] = 0;
                    }
                }
                FbPlayer_SpawnPosFx(player, 122, &player->pos, 0);
                FbSound_PlaySfxA(4, 1, 0, 0, -1);
                player->action_state = 21;
            }
            break;
        case 21:
            if (fb_player_has_flag(player, 1) && fb_model_is_state(player->model, 1)) {
                if (player->status_fx_a) {
                    FbFx_SetCallback(player->status_fx_a, 0, 0, 0);
                    FbFx_Release(player->status_fx_a);
                    player->status_fx_a = 0;
                }
                FbColMgr_Unregister(FbColMgr_Get(), player->entity_id_ptr);
                FbPlayer_DetachModel(player);
                FbPlayer_ClearAttach(player);
                if (g_FbPlayerWorldPtr) {
                    FbWorld_UnloadSlot(g_FbPlayerWorldPtr, player->slot_index);
                    FB_VEC3_COPY_RAW(&warp_pos, &player->pos);
                    player->warp_fx_obj = FbWarpFx_Create(player->entity_id_ptr, player->slot_index, player->warp_flag, 1, &warp_pos, player->rot_yaw);
                }
                if (player->shadow)
                    player->shadow->flags |= 1;
                player->action_state = 27;
            }
            break;
        case 28:
            if (fb_player_has_flag(player, 1) && g_FbPlayerWorldPtr && FbWorld_IsSlotReady(g_FbPlayerWorldPtr, player->slot_index) == 1 && !FbPlayer_IsLoading(player)) {
                FbPlayerBase_ApplyScale(player, player->scale_x, 4);
                FbPlayer_EquipWeapon(player, player->cur_weapon_key);
                FbPlayer_EquipShield(player, player->alt_weapon_key, 1);
                player->state_flags |= 64;
                FbModel_ShowAfterWarp(player->model);
                player->model->vis_flags &= ~1u;
                FbPlayer_SpawnPosFx(player, 121, &player->pos, 0);
                FbSound_PlaySfxA(4, 1, 0, 0, -1);
                for (idx = 0; idx < 3; idx++) {
                    if (player->attached_fx[idx]) {
                        FbFx_Release(player->attached_fx[idx]);
                        player->attached_fx[idx] = 0;
                    }
                }
                player->action_state = 22;
            }
            break;
        case 22:
            if (!fb_model_is_state(player->model, 3)) {
                player->state_flags &= ~2u;
                player->state_flags &= ~1u;
                player->state_flags &= ~32u;
                player->state_flags &= ~64u;
                player->state_flags &= ~256u;
                player->state_flags &= ~4u;
                for (idx = 0; idx < 4; idx++) {
                    player->palette_slots[idx] = -1;
                    player->palette_flags[idx] = 0;
                }
                player->warp_flag = 0;
                FbPlayer_ResetIdle(player);
            }
            break;
        case 4:
        case 15:
            if (!FbPlayer_IsAnimPlaying(player)) {
                player->action_state = 0;
                player->anim_phase = 0;
            }
            break;
        case 14:
            if (!FbPlayer_IsAnimPlaying(player))
                player->anim_phase = 10;
            break;
        case 0:
            if (!FbPlayer_IsAnimPlaying(player))
                player->anim_phase = 0;
            break;
        }
    } else if (player->action_state == 27 && player->warp_fx_obj && FbWarpFx_IsComplete(player->warp_fx_obj) == 1) {
        for (idx = 0; idx < 3; idx++) {
            if (player->attached_fx[idx]) {
                FbFx_Release(player->attached_fx[idx]);
                player->attached_fx[idx] = 0;
            }
        }
        FbWarpFx_Destroy(player->warp_fx_obj);
        player->warp_fx_obj = 0;
        FbPlayer_ReloadModel(player, 1);
        if (player->model)
            player->model->vis_flags &= ~1u;
        player->action_state = 28;
    }

    if (fb_player_has_flag(player, 16) && !fb_player_has_flag(player, 0x800000u) && FbPlayer_IsLocalEntity(player->entity_id_ptr) && player->model && player->model->render_ready) {
        focus_pos.x = player->render_pos.x;
        focus_pos.y = FB_ROUND_MUL_SCALE(player->scale_z, 7373);
        focus_pos.z = player->render_pos.z;
        FbCamera_UpdateFocus(&focus_pos);
    }
    if (player->weapon_model)
        FbWeaponModel_Update(player->weapon_model);
    if (player->frame_age < 255)
        player->frame_age++;
    FB_SET_POS_VEC(&tile_pos, player->pos.x, player->pos.y, player->pos.z);
    found_obj = FbField_QueryTile(&tile_pos, 256);
    if (found_obj && !fb_tile_has_flag(FB_AS_TILE(found_obj), 0x10000u))
        FbVec3_CopyInto(&player->safe_pos, &player->pos);
    FbPlayer_UpdateBase(player);
    if (player->net_sync_active) {
        if (player->net_sync_mode && player->action_state != 12)
            FbPlayer_FinishNetSync(player);
        player->net_sync_ticks++;
        if (FB_INT(player->net_sync_ticks) > 150)
            FbPlayer_FinishNetSync(player);
    }
}

#ifdef __cplusplus
}
#endif
