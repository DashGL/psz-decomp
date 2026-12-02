// FUN_02044eb0 - readable. matched: src/arm9/FUN_02044eb0.c
/* Record attach_node and attach_joint on model when attach_node is non-null. */
#include <psz_model3d.h>

s32 AttachedModel3D_SetAttachTarget(Model3D *model, void *attach_node, u32 attach_joint)
{
    if (attach_node) {
        model->attach_node = attach_node;
        model->attach_joint = attach_joint;
    }
    return 0;
}
