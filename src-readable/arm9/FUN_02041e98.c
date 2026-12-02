// FUN_02041e98 - readable. matched: src/arm9/FUN_02041e98.c
/* Detach animations, free both animation buffer arrays, run base destruction, and delete the model. */
#include <psz_stage_v4.h>

Model3DNodeV4 *Model3D_Delete(Model3DNodeV4 *model)
{
    STAGE_V4_ASSIGN_VTABLE(model->vtable, g_Model3DVtableV4);
    Model3D_DetachAllAnimsV4(model);
    if (model->anim_buf_b)
        psz_delete_array(model->anim_buf_b);
    if (model->anim_buf_a)
        psz_delete_array(model->anim_buf_a);
    SceneRenderObj_BaseDtorV4(model);
    psz_delete(model);
    return model;
}
