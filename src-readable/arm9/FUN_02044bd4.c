// FUN_02044bd4 - readable. matched: src/arm9/FUN_02044bd4.c
/* Allocate a collision handle for shape unless its disabled flag is set. */
#include <psz_model3d.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 ColliderShape_Alloc(ColliderShape *shape, void *box_buf, void *default_vec, void *user_data)
{
    s32 is_disabled = PSZ_M3D_BOOL_INT(shape->flags & COLLIDER_SHAPE_FLAG_DISABLED);

    if (is_disabled)
        return 0;
    shape->handle = ColliderMgr_AllocHandle(ColliderMgr_GetInstance(), box_buf, 1, default_vec, user_data);
    return 1;
}

#ifdef __cplusplus
}
#endif
