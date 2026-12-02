// FUN_0203515c - readable. matched: src/arm9/FUN_0203515c.c
/* Query the stage floor grid at an XZ point after checking blocking and touch zones. */
#include <psz_stage_v5.h>

StageFloorQueryV5 *StageFloor_QueryPointV5(StageFloorQueryV5 *query, VecFx32 *world_pt, u32 query_kind)
{
    s32 xz_pair[2];
    u32 grid_shift;

    if (!query->grid)
        return 0;

    query->hit_count = 0;
    query->kind = query_kind;
    STAGE_V5_LOAD_XZ_PAIR(xz_pair, world_pt);
    grid_shift = FloorGrid_GetShiftV5(query->grid);
    xz_pair[0] >>= grid_shift;
    xz_pair[1] >>= grid_shift;

    {
        StageFloorQueryV5 *matched_query = 0;
        s32 is_blocked = 0;
        s32 is_touched = 0;
        s32 zone_idx;
        for (zone_idx = 0; zone_idx < STAGE_FLOOR_ZONE_COUNT; zone_idx++) {
            s32 zone_hit = FloorZone_TestPointV5(&query->zones[zone_idx], xz_pair);
            if (zone_hit == STAGE_FLOOR_HIT_BLOCKED) {
                is_blocked = 1;
                break;
            }
            if (zone_hit == STAGE_FLOOR_HIT_TOUCHED)
                is_touched = 1;
        }

        if (!is_blocked
            && FloorGrid_QueryV5(query->grid, xz_pair, FloorGrid_OnHitCbV5, query)
            && query->hit_count) {
            if (is_touched)
                query->flags |= STAGE_FLOOR_FLAG_TOUCHED;
            matched_query = query;
        }
        return matched_query;
    }
}
