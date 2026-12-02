// FUN_02044bbc - readable. matched: src/arm9/FUN_02044bbc.c
/* Release the stored collision handle via ColliderMgr and reset it to invalid. */
#include <psz_model3d.h>

ColliderShape *ColliderShape_Release(ColliderShape *shape)
{
    ColliderMgr_ReleaseHandle(ColliderMgr_GetInstance(), shape->handle);
    shape->handle = COLLIDER_HANDLE_NONE;
    return shape;
}
