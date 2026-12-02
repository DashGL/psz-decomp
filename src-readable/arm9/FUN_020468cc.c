// FUN_020468cc - readable. matched: src/arm9/FUN_020468cc.c
/* Destructor for a model animation controller: detach blend, unbind, and free slot. */
#include <psz_stage_v2.h>

ModelAnimCtrl *ModelAnimCtrl_Dtor(ModelAnimCtrl *ctrl)
{
    ctrl->vtable = g_ModelAnimCtrlVtable;
    ModelAnimCtrl_DetachBlend(ctrl);
    ModelRender_UnbindAnim(ctrl->render_obj, ctrl->slot);
    psz_delete_array(ctrl->slot);
    ctrl->slot = 0;
    return ctrl;
}
