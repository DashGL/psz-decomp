// FUN_020bf3ac - readable. matched: src/arm9/FUN_020bf3ac.c
/* Allocate and copy a shape entry list from the collision pool and store its bounds metadata. */
#include <psz_engine_v5.h>

s32 Col2D_ShapeSetEntries(Col2dShapeSet *shape_set, Col2dShapeEntry *src_entries,
                          s32 entry_count, s32 *bounds_vec, s32 *offset_vec)
{
    Col2dShapeEntry *dst_entries;
    s32 entry_idx;

    shape_set->entries = 0;
    shape_set->entry_count = 0;
    dst_entries = Col2D_AllocShapeEntries(Col2D_GetPool(), entry_count);
    if (!dst_entries)
        return 0;
    for (entry_idx = 0; entry_idx < entry_count; entry_idx++) {
        dst_entries[entry_idx].kind = src_entries[entry_idx].kind;
        dst_entries[entry_idx].flags = src_entries[entry_idx].flags;
        dst_entries[entry_idx].layer = src_entries[entry_idx].layer;
        dst_entries[entry_idx].inner = src_entries[entry_idx].inner;
        dst_entries[entry_idx].user_tag = src_entries[entry_idx].user_tag;
    }
    shape_set->entries = dst_entries;
    shape_set->entry_count = entry_count;
    shape_set->offset_x = offset_vec[0];
    shape_set->offset_y = offset_vec[1];
    shape_set->bounds_a = bounds_vec[0];
    shape_set->bounds_b = bounds_vec[1];
    shape_set->bounds_c = bounds_vec[2];
    return 1;
}
