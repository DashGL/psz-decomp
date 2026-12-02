// FUN_020be534 - readable. matched: src/arm9/FUN_020be534.c
/* Copy a 3D world position vector into the collision shape object at the given slot index. */
#include <psz_engine_v4.h>

void Col2DMgr_SetSlotPosition(Col2DMgr *mgr, s32 index, const VecFx32 *pos)
{
    Col2DShapeObj *shape_obj = Col2DMgr_GetShapeObjByIndex(mgr, index);

    if (shape_obj) {
        shape_obj->world_pos.x = pos->x;
        shape_obj->world_pos.y = pos->y;
        shape_obj->world_pos.z = pos->z;
    }
}
