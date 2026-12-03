// FUN_020759f0 - readable. matched: src/arm9/FUN_020759f0.c
//
// Initializes a player actor on area entry, applying equipment state, setting
// lobby or field walk speed, binding its model, and optionally spawning an
// overhead player indicator effect.

#include "psz_arm9_final_c.h"

void FieldActor_EnterArea(FcAreaActor *actor)
{
    FcSpawnEffectDesc effect;
    FcAreaInfo5 area;
    VecFx32 indicator_pos;
    int idx = 0;
    FcAreaMgrState *area_mgr;

    FC_ActorBaseEnterArea(actor);
    if (!actor->initialized) {
        FC_ActorInitStatsOnce(actor);
        actor->initialized = 1;
    }
    FC_ActorResetState(actor);
    FC_ActorApplyEquipB(actor, actor->equip_data_b, 0);
    FC_ActorApplyEquipA(actor, actor->equip_data_a);
    area_mgr = FC_STAGE_AREA_STATE;
    area.words[0] = area_mgr->area_words[0];
    area.words[1] = area_mgr->area_words[1];
    area.words[2] = area_mgr->area_words[2];
    area.words[3] = area_mgr->area_words[3];
    area.words[4] = area_mgr->area_words[4];
    actor->walk_speed = FC_AreaIsLobbyMode(&area, 0) ? 0x400 : 0x2b8;
    actor->action_state = 0x18;
    actor->target_id = -1;
    FC_ActorBindModel(actor, actor->model_id, 4);
    actor->status_flags |= 8;
    if (FC_PlayerSlotActive(actor->player_slot) == 1 &&
        FC_NOT_ZERO(FC_SELECT_BOOL(actor->status_flags & 0x01000000))) {
        actor->status_flags &= ~2;
        actor->status_flags &= ~1;
    }
    if (FC_OverheadFxEnabled) {
        effect.h0 = 0xffff;
        effect.h1 = 0xffff;
        for (idx = 0; idx < 5; idx++)
            effect.h2[idx] = 0xffff;
        effect.w4 = -1;
        effect.w5 = -1;
        effect.w6 = 0x1000;
        effect.flags = 0;
        vec3_set(&effect.pos, 0, 0, 0);
        vec3_set(&effect.scale, 0x1000, 0x1000, 0x1000);
        effect.rot0 = 0;
        effect.rot1 = 0;
        effect.rot2 = 0;
        effect.rot3 = 0;
        effect.w16 = -1;
        effect.flags |= 2;
        effect.w17 = -1;
        effect.w18 = -1;
        effect.w19 = -1;
        effect.w20 = 0;
        effect.effect_id = 0x95;
        effect.owner_slot = -1;
        effect.w23 = 0;
        effect.w24 = 0;
        vec3_set(&indicator_pos, actor->pos.x, actor->pos.y + 205, actor->pos.z);
        effect.pos = indicator_pos;
        effect.effect_id = 5;
        effect.owner_slot = actor->player_slot;
        actor->indicator = FC_EffectSpawn(&effect, 0, 0);
        if (actor->indicator)
            actor->indicator->flags &= ~1;
    }
    actor->combo_step = -1;
}
