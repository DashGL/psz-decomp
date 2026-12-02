// FUN_020bf320 - readable. matched: src/arm9/FUN_020bf320.c
/* Compute the merged bounding box across all enabled shapes in a ColPayload; return 1 if any enabled. */
#include <psz_engine_ext.h>

s32 ColPayload_ComputeBounds(ColPayload *rec)
{
    ColShape *cur_shape;
    s32 shape_count;
    s32 shape_idx;
    s32 has_bounds = 0;
    s32 shape_aabb[3];

    ColBounds_Copy(rec->aabb, g_ColZeroBounds);
    cur_shape = rec->storage.shapes;
    shape_count = rec->storage.shape_count;
    for (shape_idx = 0; shape_idx < shape_count; shape_idx++, cur_shape++) {
        s32 disabled = !!(cur_shape->flags & COL_SHAPE_FLAG_DISABLED);

        if (disabled == 0) {
            if (has_bounds) {
                ColShape_ComputeAabb(&cur_shape->geom, shape_aabb);
                ColBounds_Merge(rec->aabb, rec->aabb, shape_aabb);
            } else {
                ColShape_ComputeAabb(&cur_shape->geom, shape_aabb);
                ColBounds_Copy(rec->aabb, shape_aabb);
                has_bounds = 1;
            }
        }
    }
    return has_bounds;
}
