// FUN_02044c50 - readable. matched: src/arm9/FUN_02044c50.c
/* Rebuild the 36-byte collision shape temp buffer and submit it when handle is valid. */
#include <psz_model3d.h>

void ColliderShape_Sync(ColliderShape *shape)
{
    ColliderShapeBuild built;

    if (shape->handle != COLLIDER_HANDLE_NONE &&
        ColliderShape_BuildTemp(&built, &shape->desc, &shape->pos, shape->rot_y))
        ColliderMgr_UpdateShape(ColliderMgr_GetInstance(), shape->handle, 0, &built);
}
