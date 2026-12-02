// FUN_02099f1c - readable. matched: src/arm9/FUN_02099f1c.c
/* Reset all 15 zone grid slots and ensure the zone is registered with ColliderMgr. */
#include <psz_world_fx.h>

void FieldZoneGrid_Reset(FieldZoneGrid *zone_grid)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < FIELD_ZONE_GRID_SLOTS; slot_idx++) {
        zone_grid->slot_ids[slot_idx] = -1;
        zone_grid->slot_counts[slot_idx] = 0;
    }
    if (!ColliderMgr_HasZone(ColliderMgr_GetInstance(), zone_grid->zone_id))
        ColliderMgr_RegisterZone(ColliderMgr_GetInstance(), zone_grid->zone_id);
}
