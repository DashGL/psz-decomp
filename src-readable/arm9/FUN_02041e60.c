// FUN_02041e60 - readable. matched: src/arm9/FUN_02041e60.c
/* Detach all animations, free both animation buffer arrays, and run base scene render destruction. */
#include <psz_stage_v4.h>

Model3DNodeV4 *Model3D_DtorA(Model3DNodeV4 *model)
{
    STAGE_V4_ASSIGN_VTABLE(model->vtable, g_Model3DVtableV4);
    Model3D_DetachAllAnimsV4(model);
    if (model->anim_buf_b)
        psz_delete_array(model->anim_buf_b);
    if (model->anim_buf_a)
        psz_delete_array(model->anim_buf_a);
    SceneRenderObj_BaseDtorV4(model);
    return model;
}
