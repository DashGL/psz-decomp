// FUN_02037668 - readable. matched: src/arm9/FUN_02037668.c
/* Find the first enabled collision hit entry with geometry and write its XZ center and radius. */
#include <psz_stage_v4.h>

s32 StageColHitSet_FindFirstAabb(StageColHitSetV4 *hit_set, VecFx32 *out_center, u32 *out_radius)
{
    s32 idx;
    for (idx = 0; idx < hit_set->entry_count; idx++) {
        StageColHitEntryV4 *entry = &hit_set->entries[idx];
        u32 is_enabled = STAGE_V4_BIT0_BOOL(entry->flags);
        if (is_enabled) {
            void *col_tbl = ColTable_GetInstanceV4();
            void *geom = ColTable_GetShapeGeomV4(col_tbl, entry->shape_id, 0);
            if (geom) {
                u32 aabb[3];
                ColShape_ComputeAabbV4(geom, aabb);
                out_center->x = aabb[0];
                out_center->y = 0;
                out_center->z = aabb[1];
                *out_radius = aabb[2];
                return 1;
            }
        }
    }
    return 0;
}
