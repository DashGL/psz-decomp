// FUN_02072750 - readable. matched: src/arm9/FUN_02072750.c
/* Update a collider slot's XZ position from a 3D world vector. */
#include <psz_action_ui.h>

void ColliderPool_SetSlotPos(ColliderPool *pool, int slot_idx, const VecFx32 *pos)
{
    ColliderPool_SetSlotXZ(pool, slot_idx, pos->x, pos->z);
}
