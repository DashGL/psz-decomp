// FUN_02044c34 - readable. matched: src/arm9/FUN_02044c34.c
/* Update shape position and Y rotation angle, then sync the live collision volume. */
#include <psz_model3d.h>

void ColliderShape_SetPose(ColliderShape *shape, const VecFx32 *pos, u32 rot_y)
{
    VecFx32 *dst_pos = &shape->pos;

    *dst_pos = *pos;
    shape->rot_y = rot_y;
    ColliderShape_Sync(shape);
}
