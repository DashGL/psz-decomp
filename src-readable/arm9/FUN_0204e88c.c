// FUN_0204e88c - readable. matched: src/arm9/FUN_0204e88c.c
/* Return 1 when the horizontal XZ distance between two VecFx32 positions is strictly less than radius. */
#include <psz_combat.h>

s32 CombatMath_IsWithinRadiusXZ(const VecFx32 *pos_a, const VecFx32 *pos_b, fx32 radius)
{
    s32 within_range = 0;
    s32 delta_x = (pos_a->x - pos_b->x) >> 8;
    s32 delta_z = (pos_a->z - pos_b->z) >> 8;
    s32 scaled_rad = radius >> 8;

    if (scaled_rad * scaled_rad > delta_x * delta_x + delta_z * delta_z)
        within_range = 1;
    return within_range;
}
