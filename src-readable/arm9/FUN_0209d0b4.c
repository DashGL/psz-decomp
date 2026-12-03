// FUN_0209d0b4 - readable. matched: src/arm9/FUN_0209d0b4.c
/* Construct a gate mechanism stage object (type 18), bind its four triggers and model, and set initial state flag. */
#include "psz_game_v10.h"

void *StageObj_InitGateMechanism(G10StageGateObj *obj, void *spawn_input)
{
    G10StageTriggerParams cfg_params;
    VecFx32 init_pos, trig_pos;
    int yaw, obj_id;

    G10_StageObjBaseInit(obj, spawn_input, G10_STAGE_TYPE_GATE);
    G10_StageSubInit(&obj->sub_vtable, G10_StageObjGetId(obj));
    obj->vtable = G10_GateVtableMain;
    obj->sub_vtable = G10_GateVtableSub;
    obj->cfg = *obj->cfg_ptr;
    obj->state_ptr = G10_StageObjGetStateHandle(obj);
    yaw = obj->angle;
    init_pos = obj->pos;
    G10_StageModelInit(obj->model_ctrl, &init_pos, G10_AS_U16(yaw));
    G10_StageObjBindTrigger(obj->trig_slot_0, obj->cfg->trig_2, 1, 1);
    G10_StageObjBindTrigger(obj->trig_slot_1, obj->cfg->trig_3, 1, 0);
    G10_StageObjBindTrigger(obj->trig_slot_2, obj->cfg->trig_0, 1, 1);
    G10_StageObjBindTrigger(obj->trig_slot_3, obj->cfg->trig_1, 1, 0);
    obj->gate_flags = 0;
    obj->gate_state_0 = 0;
    obj->gate_state_1 = 0;
    yaw = obj->angle;
    trig_pos = obj->pos;
    obj_id = G10_StageObjGetId(obj);
    G10_StageParamsInit(&cfg_params, &trig_pos, yaw, obj_id, 19, 4);
    G10_StageParamsApply(obj->model_ctrl, cfg_params);
    G10_StageSubSetParam(&obj->sub_vtable, obj->cfg->action_param);
    G10_StageModelLoad(obj->model_ctrl, G10_GateModelName, 0);
    G10_StageModelRegister(obj->model_ctrl, G10_StageObjGetId(obj));
    obj->timer_a = 0;
    obj->timer_b = 20;
    if (G10_ENUM_BOOL(*obj->state_ptr & 1))
        obj->gate_flags |= 2;
    return obj;
}
