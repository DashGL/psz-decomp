// FUN_02092744 - readable. matched: src/arm9/FUN_02092744.c
/* Construct a field trap hazard object, initialize its collider parameters and bounds, and set its timer. */
#include <psz_ui_v7.h>

FieldTrapObj *FieldTrapObj_Ctor(FieldTrapObj *trap, void *spawn_desc)
{
    FieldTrapParams trap_params;
    VecFx32 init_pos;
    VecFx32 spawn_pos;

    FieldObj_InitBase(trap, spawn_desc, FIELD_OBJ_KIND_TRAP);
    FieldHazard_InitBase(&trap->sub_vtable, FieldObj_GetObjectId(trap));
    trap->vtable = g_FieldTrapMainVtable;
    trap->sub_vtable = g_FieldTrapSubVtable;
    {
        s32 spawn_yaw = trap->yaw;
        init_pos = trap->position;
        FieldCollider_Init(trap->collider_ctx, &init_pos, spawn_yaw);
        trap->config = *trap->cfg_ref;
        trap->velocity = g_Vec3ZeroConst;
        trap->state_a = 0;
        trap->state_b = 0;
        trap->home_pos = g_Vec3ZeroConst;
        trap->home_pos = trap->position;
        spawn_yaw = trap->yaw;
        spawn_pos = trap->position;
        FieldTrap_BuildParams(&trap_params, &spawn_pos, spawn_yaw, FieldObj_GetObjectId(trap),
                              FIELD_TRAP_PARAM_KIND, FIELD_TRAP_PARAM_SUB);
    }
    trap_params.words[6] = FIELD_TRAP_PARAM_EXTRA;
    FieldCollider_ApplyParams(trap->collider_ctx, trap_params);
    FieldHazard_SetConfig(&trap->sub_vtable, *trap->config);
    FieldCollider_SetBounds(trap->collider_ctx, &g_FieldTrapBoundsConst, 0);
    FieldCollider_BindOwner(trap->collider_ctx, FieldObj_GetObjectId(trap));
    trap->timer = FIELD_TRAP_INIT_TIMER;
    return trap;
}
