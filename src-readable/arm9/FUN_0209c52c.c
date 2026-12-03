// FUN_0209c52c - readable. matched: src/arm9/FUN_0209c52c.c
/* Replace a stage beacon slot (0..3) with a new descriptor at the given position and activate it. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void StageBeaconGroup_SpawnSlot(StageBeaconGroup *grp, s32 slot_idx, s32 beacon_kind, s32 *pos_xyz)
{
    if (slot_idx >= 0 && slot_idx < STAGE_BEACON_SLOTS) {
        if (grp->beacons[slot_idx]) {
            delete grp->beacons[slot_idx];
            grp->beacons[slot_idx] = 0;
        }
        StageBeaconDesc *slot_desc = &grp->descs[slot_idx];
        slot_desc->pos_x = pos_xyz[0];
        slot_desc->pos_y = pos_xyz[1];
        slot_desc->pos_z = pos_xyz[2];
        slot_desc->beacon_kind = beacon_kind;
        slot_desc->slot_key = slot_idx + STAGE_BEACON_KEY_BASE;
        grp->beacons[slot_idx] = StageBeacon_Create(slot_desc);
        if (grp->beacons[slot_idx])
            grp->beacons[slot_idx]->activate();
    }
}

#ifdef __cplusplus
}
#endif
