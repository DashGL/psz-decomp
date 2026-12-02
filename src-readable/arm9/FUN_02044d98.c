// FUN_02044d98 - readable. matched: src/arm9/FUN_02044d98.c
/* Construct an AttachedModel3D, install its vtable, and clear parent attachment state. */
#include <psz_model3d.h>

Model3D *AttachedModel3D_Ctor(Model3D *model, void *res_a, void *res_b, void *res_c, u16 flags, void *ctx)
{
    Model3D_Ctor(model, res_a, res_b, res_c, flags, ctx);
    model->vtable = MODEL3D_CLEAR_VTABLE_PTR(g_AttachedModel3DVtable);
    model->parent = 0;
    model->attach_node = 0;
    model->attach_joint = COLLIDER_HANDLE_NONE;
    return model;
}
