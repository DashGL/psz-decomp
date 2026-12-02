// FUN_02044b80 - readable. matched: src/arm9/FUN_02044b80.c
/* Initialize a ColliderShape with an invalid handle, default desc, pos, and rot_y. */
#include <psz_model3d.h>

ColliderShape *ColliderShape_Init(ColliderShape *shape, const VecFx32 *pos, u32 rot_y)
{
    shape->handle = COLLIDER_HANDLE_NONE;
    ColliderShapeDesc_Init(&shape->desc);
    shape->pos = *pos;
    shape->rot_y = rot_y;
    shape->flags = 0;
    return shape;
}
