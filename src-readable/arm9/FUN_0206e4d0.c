// FUN_0206e4d0 - readable. matched: src/arm9/FUN_0206e4d0.c
/* Construct a model render object with unit scale, zeroed transform, and initial Y-rotation matrix. */
#include <psz_gameplay_v5.h>

ModelRenderObj *ModelRenderObj_Ctor(ModelRenderObj *obj, void *resource, u32 res_arg, u32 model_id, u32 init_param)
{
    u32 trig_idx;
    const s16 *trig_tbl = g_TrigSinCosTable;

    obj->vtable = g_RenderModelVtable;
    obj->_unk04 = 0;
    obj->_unk08 = 0;
    obj->_unk0c = 0;
    obj->_unk10 = 0;
    obj->model_id = GP5_AS_U16(model_id);
    obj->flags = 0;
    obj->yaw_angle = 0;
    obj->pitch_angle = 0;
    obj->pre_draw_cb = 0;
    obj->post_draw_cb = 0;
    obj->pre_draw_ctx = 0;
    obj->post_draw_ctx = 0;
    obj->init_param = init_param;
    obj->resource = resource;
    obj->res_arg = res_arg;
    ModelRes_InitMesh(obj->mesh_data, obj->resource);
    obj->scale.x = FX32_ONE;
    obj->base_scale.x = FX32_ONE;
    obj->scale.y = FX32_ONE;
    obj->base_scale.y = FX32_ONE;
    obj->scale.z = FX32_ONE;
    obj->base_scale.z = obj->scale.z;
    obj->pos.x = 0;
    obj->pos.y = 0;
    obj->pos.z = 0;
    trig_idx = obj->yaw_angle >> 4;
    Mtx_RotY33(&obj->rot_mtx, trig_tbl[trig_idx * 2], trig_tbl[trig_idx * 2 + 1]);
    obj->flags |= RENDER_MODEL_FLAG_ACTIVE;
    return obj;
}
