// FUN_020a29b0 - readable. matched: src/arm9/FUN_020a29b0.c
/* Construct a breakable stage crate object (type 33), configure difficulty HP and variant, and send sync packet if alone. */
#include "psz_game_v10.h"

void *StageBreakable_Init(G10BreakableObj *obj, void *spawn_input)
{
    G10StageTriggerParams trig_cfg;
    u8 packet[12], code[4];
    VecFx32 init_pos, trig_pos;
    char *zone_group;
    G10BreakableCfg *cfg;
    int idx, val, peer_count;
    u16 yaw;

    G10_StageObjBaseInit(obj, spawn_input, G10_STAGE_TYPE_BREAKABLE);
    G10_StageSubInit(&obj->sub_vtable, G10_StageObjGetId(obj));
    obj->vtable = G10_BreakableVtableMain;
    obj->sub_vtable = G10_BreakableVtableSub;
    obj->cfg = *obj->cfg_ptr;
    obj->state_ptr = G10_StageObjGetStateHandle(obj);
    G10_StageObjBindTrigger(obj->trig_0, obj->cfg->trig_0, 1, 1);
    G10_StageObjBindTrigger(obj->trig_1, obj->cfg->trig_1, 1, 0);
    yaw = obj->angle;
    init_pos = obj->pos;
    G10_StageModelInit(obj->model_ctrl, &init_pos, yaw);
    obj->sync_flags = 0;
    obj->hit_counter = 0;
    obj->max_hits = 1;
    obj->broken_flag = 0;
    obj->difficulty_hp = 0;
    for (idx = 0; idx < 4; idx++) {
        obj->slot_vecs[idx] = G10_DefaultOffsetDat;
        obj->slot_vals[idx] = 0;
    }
    obj->sub_flags |= 128;
    obj->timer_a = 0;
    obj->timer_b = 18;
    yaw = obj->angle;
    trig_pos = obj->pos;
    G10_StageParamsInit(&trig_cfg, &trig_pos, yaw, G10_StageObjGetId(obj), 20, 2);
    G10_StageParamsApply(obj->model_ctrl, trig_cfg);
    G10_StageSubSetParam(&obj->sub_vtable, obj->cfg->sub_param);
    cfg = obj->cfg;
    val = -1;
    if (!cfg->variant_type)
        val = 4;
    else if (cfg->variant_type == 1)
        val = 0;
    else if (cfg->variant_type == 2)
        val = 3;
    else if (cfg->variant_type == 3)
        val = 1;
    else if (cfg->variant_type == 4)
        val = 5;
    obj->variant_val = val;
    G10_StageModelLoad(obj->model_ctrl, G10_BreakableModelName, 0);
    G10_StageModelRegister(obj->model_ctrl, G10_StageObjGetId(obj));
    obj->max_hits = obj->cfg->hits_needed;
    val = G10_DifficultyTable[13];
    if (val == 1)
        obj->difficulty_hp = 15;
    else if (val == 2)
        obj->difficulty_hp = 10;
    else
        obj->difficulty_hp = 25;
    val = *obj->state_ptr;
    if (!G10_ENUM_BOOL(val & 8) && !G10_ENUM_BOOL(val & 4) && G10_ENUM_BOOL(val & 1)) {
        zone_group = G10_StageZoneInfoPtr + 20;
        peer_count = G10_ZoneGetPeerCount(zone_group);
        if (G10_ZoneHasLocalPlayer(zone_group, G10_LocalPlayerGetId()))
            --peer_count;
        if (!peer_count && !(obj->sync_flags & 2)) {
            G10_StageObjReadCode(code, obj);
            G10_BreakableBuildPacket(packet, code, G10_AS_S8(G10_StageObjGetId(obj)), 2);
            G10_NetQueueStagePacket(packet);
            obj->sync_flags |= 2;
        }
    }
    return obj;
}
