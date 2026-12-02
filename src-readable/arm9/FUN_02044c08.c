// FUN_02044c08 - readable. matched: src/arm9/FUN_02044c08.c
/* Copy src_desc into shape->desc when forced or unset, then sync the live shape. */
#include <psz_model3d.h>

#ifdef __cplusplus
extern "C" {
#endif

void ColliderShape_SetDesc(ColliderShape *shape, const ColliderShapeDesc *src_desc, s32 force)
{
    if (force || PSZ_M3D_BOOL_INT(shape->desc.shape_type == COLLIDER_HANDLE_NONE)) {
        shape->desc.shape_type = src_desc->shape_type;
        COLLIDER_DESC_COPY_PARAMS(&shape->desc, src_desc);
        ColliderShape_Sync(shape);
    }
}

#ifdef __cplusplus
}
#endif
