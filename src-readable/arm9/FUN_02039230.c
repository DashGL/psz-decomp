// FUN_02039230 - readable. matched: src/arm9/FUN_02039230.c
/* Construct a full player entity, initialize combat/buff state, clamp vitals, and register its interface. */
#define FB_SELF_02039230
#include "psz_arm9_final_b.h"

FbPlayerObj *PlayerObj_Init(FbPlayerObj *player, FbPlayerSourceCfg *source_cfg, int entity_id, FbEquipKeyHeader *weapon_key, void *alt_key)
{
    int idx;
    void *combat_iface;

    FbPlayerBase_Construct(player, source_cfg, entity_id, entity_id, weapon_key->anim_index, FB_INT(weapon_key->flags & 15) - 1, 2);
    FbCombatIface_Init(&player->vtable_iface);
    player->vtable_main = FB_U32(g_FbPlayerObjVtblMain);
    player->vtable_sub = FB_U32(g_FbPlayerObjVtblSub);
    player->vtable_iface = FB_U32(g_FbPlayerObjVtblIface);
    player->state_flags = 0;
    player->move_speed = 0;
    player->last_speed = 0;
    player->walk_speed = 696;
    player->run_accel = 409;
    player->turn_speed = 0;
    player->target_yaw = 0;
    player->cur_yaw = 0;
    player->pitch_angle = 0;
    player->roll_angle = 0;
    player->action_step = 0;
    player->combo_index = -1;
    player->chain_count = 0;
    player->target_handle = -1;
    player->guard_state = 0;
    player->dodge_state = 0;
    player->warp_flag = 0;
    player->foot_state = 0;
    player->base_tint_angle = 0;
    FbBuffMgr_Init(player->buff_mgr, entity_id);
    player->weapon_model = 0;
    player->shield_model = 0;
    FbMem_ZeroBytes(player->attached_fx, 12);
    FB_CLEAR_STATUS_FX_A(player);
    player->status_fx_b = 0;
    player->warp_fx_obj = 0;
    player->char_level = source_cfg->level_val;
    player->pb_gauge = 100;
    player->pb_timer = 0;
    player->pb_sub = 0;
    player->pb_flags = 0;
    player->hit_flash = 0;
    player->blink_flag = 0;
    player->sound_flag = 0;
    player->invuln_timer = -1;
    player->hide_countdown = 0;
    player->step_counter = 0;
    player->frame_age = 0;
    player->anim_flag = 0;
    player->idle_flag = 0;
    player->idle_timer = 0;
    player->net_sync_active = 0;
    player->net_sync_mode = 1;
    player->net_sync_scale = 4096;
    player->net_sync_ticks = 0;
    player->ai_state = 0;
    player->ai_target_id = -1;
    player->action_state = 0;
    player->ext_flag_a = 0;
    player->ext_flag_b = 0;
    player->ext_flag_c = 0;
    player->ext_flag_d = 0;
    player->camera_dist_sq = -4096;
    player->vel_x = 0;
    player->vel_y = 0;
    player->vel_z = 0;
    player->last_speed = 0;
    player->last_vel_x = 0;
    player->last_vel_y = 0;
    player->last_vel_x = 0;
    player->safe_pos_x = 0;
    player->safe_pos_y = 0;
    player->safe_pos_z = 0;
    player->combat_flags |= 2;

    for (idx = 0; idx < 8; idx++)
        player->trail_slots[idx] = 0;
    for (idx = 0; idx < 3; idx++)
        player->attached_fx[idx] = 0;
    for (idx = 0; idx < 4; idx++) {
        player->palette_slots[idx] = -1;
        player->palette_flags[idx] = 0;
    }
    player->palette_timers[0] = 10;
    player->palette_timers[1] = 10;
    player->palette_timers[2] = 10;
    player->palette_timers[3] = 10;
    player->entity_id = entity_id;
    FbPlayerStats_LoadVitals(&player->cur_hp, player->entity_id);

    if (player->cur_hp > source_cfg->max_hp) {
        player->cur_hp = source_cfg->max_hp;
        player->vital_dirty = 0;
    }
    if (player->cur_pp > source_cfg->max_pp) {
        player->cur_pp = source_cfg->max_pp;
        player->vital_dirty = 0;
    }

    FbEquipKey_Copy(player->cur_weapon_key, weapon_key);
    FbEquipKey_Clear(player->next_weapon_key);
    combat_iface = player;
    if (player)
        combat_iface = &player->vtable_iface;
    FbEntityRegistry_Register(g_FbEntityRegistry, player->entity_id, combat_iface);
    FbEquipKey_Copy(player->alt_weapon_key, alt_key);
    player->state_flags |= 2;
    player->state_flags |= 1;
    for (idx = 0; idx < 2; idx++)
        player->prev_buff_state[idx] = 0;
    return player;
}
