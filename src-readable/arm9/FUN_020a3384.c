// FUN_020a3384 - readable. matched: src/arm9/FUN_020a3384.c
/* Construct a door-switch stage object (type 34), binding its vtables, four trigger slots, and optional model. */
#include "psz_game_v10.h"

void *StageObj_InitDoorSwitch(G10StageDoorObj *obj, void *spawn_input)
{
    G10StageTriggerParams cfg_params;
    VecFx32 init_pos, trig_pos;
    int first_id, second_id, yaw, obj_id;
    void *model_name;

    G10_StageObjBaseInit(obj, spawn_input, G10_STAGE_TYPE_DOOR_SWITCH);
    G10_StageSubInit(&obj->sub_vtable, G10_StageObjGetId(obj));
    obj->vtable = G10_DoorVtableMain;
    obj->sub_vtable = G10_DoorVtableSub;
    obj->cfg = G10_DEREF_STAGE_CFG(obj);
    yaw = obj->angle;
    init_pos = obj->pos;
    G10_StageModelInit(obj->body_76, &init_pos, G10_AS_U16(yaw));
    G10_StageObjBindTrigger(obj->trig_slot_0, obj->cfg->trig_1, 1, 1);
    G10_StageObjBindTrigger(obj->trig_slot_1, obj->cfg->trig_2, 1, 0);
    G10_StageObjBindTrigger(obj->trig_slot_2, obj->cfg->trig_0, 1, 1);
    G10_StageObjBindTrigger(obj->trig_slot_3, obj->cfg->trig_3, 1, 0);
    obj->flags_0 = 0;
    obj->flags_1 = 0;
    if (!obj->meta->kind) {
        first_id = 13;
        second_id = 14;
    } else {
        first_id = 15;
        second_id = 16;
        obj->state_val = 4;
    }
    yaw = obj->angle;
    trig_pos = obj->pos;
    obj_id = G10_StageObjGetId(obj);
    G10_StageParamsInit(&cfg_params, &trig_pos, yaw, obj_id, first_id, 4);
    cfg_params.words[6] = second_id;
    cfg_params.words[9] = 1;
    G10_StageParamsApply(obj->body_76, cfg_params);
    G10_StageSubSetParam(&obj->sub_vtable, obj->cfg->action_param);
    model_name = G10_StageObjGetModelName(obj);
    if (model_name) {
        G10_StageModelLoad(obj->body_76, model_name, 0);
        G10_StageModelRegister(obj->body_76, G10_StageObjGetId(obj));
        obj->model_timer = 20;
    }
    return obj;
}
