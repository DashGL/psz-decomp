// FUN_020468f4 - readable. matched: src/arm9/FUN_020468f4.c
/* Tear down a model animation controller, release its animation buffer, and free it. */
#include <psz_stage_v3.h>

ModelAnimCtrlV3 *ModelAnimCtrl_Delete(ModelAnimCtrlV3 *ctrl)
{
    STAGE_V3_ASSIGN_VTABLE(ctrl->vtable, g_ModelAnimCtrlVtableV3);
    ModelAnimCtrl_DetachBlendV3(ctrl);
    ModelRender_UnbindAnimV3(ctrl->render_obj, ctrl->anim_buf);
    psz_delete_array(ctrl->anim_buf);
    ctrl->anim_buf = 0;
    psz_delete(ctrl);
    return ctrl;
}
