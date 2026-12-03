// FUN_0209b100 - readable. matched: src/arm9/FUN_0209b100.c
/* Construct a stage gate/barrier object, initialize its predicates and collider, and restore saved open state. */
#include <psz_ui_v7.h>

StageGateObj *StageGateObj_Ctor(StageGateObj *gate, void *spawn_desc)
{
    VecFx32 init_pos;
    VecFx32 cur_pos;
    u16 init_yaw;

    FieldObj_InitBase(gate, spawn_desc, STAGE_GATE_OBJ_KIND);
    FieldHazard_InitBase(&gate->hazard_vtable, FieldObj_GetObjectId(gate));
    gate->vtable = g_StageGateMainVtable;
    gate->hazard_vtable = g_StageGateHazardVtable;
    gate->config = *gate->cfg_ref;
    gate->state_flags = FieldObj_GetStateFlags(gate);
    init_yaw = gate->yaw;
    init_pos = gate->position;
    FieldCollider_Init(gate->collider_ctx, &init_pos, init_yaw);
    FieldPred_Init(gate->pred_a, gate->config->pred_a_data, 1, 1);
    FieldPred_Init(gate->pred_b, gate->config->pred_b_data, 1, 0);
    FieldPred_Init(gate->pred_c, gate->config->pred_c_data, 1, 1);
    gate->gate_flags = 0;
    gate->gate_active = 1;
    gate->timer = 0;
    gate->cur_pos = g_Vec3ZeroConst;
    gate->cur_height = 0;
    cur_pos = gate->position;
    gate->base_height = cur_pos.y;
    gate->anim_step = 0;
    gate->hazard_flags |= STAGE_GATE_INIT_FLAG;
    StageGate_InitVisual(gate);
    StageGate_InitCollision(gate);
    StageGate_InitAudio(gate);
    if (gate->config->gate_style == 1)
        *gate->state_flags = 0;
    if (UIV7_ENUM_BIT(*gate->state_flags, 2))
        gate->gate_flags |= STAGE_GATE_STATE_OPENED;
    return gate;
}
