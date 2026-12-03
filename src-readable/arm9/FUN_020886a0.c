// FUN_020886a0 - readable. matched: src/arm9/FUN_020886a0.c
/* Construct a predicate-driven field switch object and register its spatial query entry. */
#include <psz_ui_v7.h>

FieldSwitchObj *FieldSwitchObj_Ctor(FieldSwitchObj *obj, void *spawn_desc)
{
    FieldSwitchComponent *comp;

    FieldObj_InitBase(obj, spawn_desc, FIELD_OBJ_KIND_SWITCH);
    obj->vtable = g_FieldSwitchVtable;
    obj->config = *obj->cfg_ref;
    FieldPred_Init(obj->pred_c, obj->config->pred_c_data, 1, 1);
    FieldPred_Init(obj->pred_d, obj->config->pred_d_data, 1, 0);
    FieldPred_Init(obj->pred_a, obj->config->pred_a_data, 0, 0);
    FieldPred_Init(obj->pred_b, obj->config->pred_b_data, 0, 0);
    obj->mode = 0;
    obj->spatial_handle = -1;
    obj->mode = obj->config->initial_mode;
    if (obj->mode == 0) {
        FieldPred_SetState(obj->pred_a, 0);
        FieldPred_SetState(obj->pred_b, 0);
    } else if (obj->mode == 1) {
        FieldPred_SetState(obj->pred_a, 1);
        FieldPred_SetState(obj->pred_b, 1);
    }
    comp = FieldObj_GetComponent(obj);
    if (comp) {
        s32 query_buf[9];
        s32 spawn_yaw = obj->yaw;
        VecFx32 spawn_pos = obj->position;

        if (SpatialQuery_Build(query_buf, comp->spatial_desc, &spawn_pos, spawn_yaw)) {
            void *spatial_mgr = SpatialMgr_GetInstance();
            if (spatial_mgr) {
                obj->spatial_handle = SpatialMgr_Register(spatial_mgr, query_buf);
                SpatialMgr_Activate(spatial_mgr, obj->spatial_handle);
            }
        }
    }
    return obj;
}
