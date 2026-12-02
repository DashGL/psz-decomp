// FUN_02044ec4 - readable. matched: src/arm9/FUN_02044ec4.c
/* Reparent model onto parent_model and bind its attachment target to parent_model->render_obj. */
#include <psz_model3d.h>

s32 AttachedModel3D_AttachToParent(Model3D *model, Model3D *parent_model, u32 joint_id)
{
    if (parent_model) {
        Model3D_UnlinkFromParent(model);
        Model3D_LinkToParent(parent_model, model);
        AttachedModel3D_SetAttachTarget(model, parent_model->render_obj, joint_id);
        model->parent = parent_model;
        return 1;
    }
    return 0;
}
