// FUN_02044d70 - readable. matched: src/arm9/FUN_02044d70.c
/* Mark shape disabled and release its collision handle if currently bound. */
#include <psz_model3d.h>

void ColliderShape_Disable(ColliderShape *shape)
{
    u32 col_handle;

    shape->flags |= COLLIDER_SHAPE_FLAG_DISABLED;
    col_handle = shape->handle;
    if (col_handle != COLLIDER_HANDLE_NONE) {
        ColliderMgr_ReleaseHandle(ColliderMgr_GetInstance(), col_handle);
        shape->handle = COLLIDER_HANDLE_NONE;
    }
}
