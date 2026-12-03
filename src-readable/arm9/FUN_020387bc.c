// FUN_020387bc - readable. matched: src/arm9/FUN_020387bc.c
/* Construct a player base object, reset transforms, bind appearance, and optionally start model loading. */
#define FB_SELF_020387BC
#include "psz_arm9_final_b.h"

FbPlayerBase *PlayerBase_InitA(FbPlayerBase *player, void *source_cfg, u32 spawn_arg, int slot_idx, int anim_idx, int anim_bank, int load_mode)
{
    void *manager, *world;

    FbTaskBase_Init(player, g_FbPlayerWorldPtr);
    FbPlayerSub_Init(&player->vtable_sub, source_cfg, spawn_arg);
    player->vtable_main = FB_U32(g_FbPlayerBaseVtblMain);
    player->vtable_sub = FB_U32(g_FbPlayerBaseVtblSub);
    player->model_obj = 0;
    player->appear_entry = 0;
    player->appear_primary = 65535;
    player->appear_secondary = 65535;
    player->slot_index = 255;
    player->rot_yaw = 0;
    player->rot_move = 0;
    player->anim_index = anim_idx;
    player->anim_bank = anim_bank;
    player->anim_phase = 0;
    player->scale_x = 4096;
    player->scale_y = 4096;
    player->scale_z = 4096;
    player->shadow_obj = 0;
    player->unk_e4 = 0;
    player->load_state = 0;
    player->voice_id = 65535;
    player->type_tag = g_FbPlayerBaseTypeTag;
    manager = g_FbPlayerMgrPtr;
    world = g_FbPlayerWorldPtr;
    FbPlayerModel_InitSlot(player->model_slot);
    player->model_obj = 0;
    player->pos_x = 0;
    player->prev_x = player->pos_x;
    player->render_x = player->prev_x;
    player->pos_y = 0;
    player->prev_y = player->pos_y;
    player->render_y = player->prev_y;
    player->pos_z = 0;
    player->prev_z = player->pos_z;
    player->render_z = player->prev_z;

    if (slot_idx >= 0 && slot_idx < 4)
        player->slot_index = slot_idx;
    if (FB_INT(player->anim_index) < 0 || FB_INT(player->anim_index) >= 18)
        player->anim_index = 0;
    if (FB_INT(player->anim_bank) < 0 || FB_INT(player->anim_bank) >= 3)
        player->anim_bank = 0;
    player->anim_combo_id = player->anim_index + 18 * player->anim_bank;
    FbPlayerModel_BindSource(player->model_slot, source_cfg);

    if (world && manager && world) {
        player->appear_entry = FbWorld_GetAppearanceEntry(world, player->slot_index);
        if (player->appear_entry) {
            player->appear_primary = player->appear_entry->primary_id;
            player->appear_secondary = player->appear_entry->secondary_id;
            FbPlayerBase_SyncAppearance(player);
        }
        switch (load_mode) {
        case 0:
            FbWorld_LoadModelSync(world, player->model_slot, player->slot_index, player->anim_combo_id);
            player->load_state = 2;
            break;
        case 1:
            FbWorld_LoadModelAsync(world, player->model_slot, player->slot_index, player->anim_combo_id);
            player->load_state = 2;
            /* fallthrough */
        default:
            player->load_state = 4;
            player->anim_combo_id = ~0u;
            break;
        }
        player->voice_id = FbWorld_LookupVoiceId(world, player->body_class);
        if (player->load_state == 2)
            FbPlayerBase_ApplyScale(player, player->scale_x, 4);
    }
    return player;
}
