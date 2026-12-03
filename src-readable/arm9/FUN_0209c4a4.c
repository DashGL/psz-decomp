// FUN_0209c4a4 - readable. matched: src/arm9/FUN_0209c4a4.c
/* Clear stage flags for all four beacon slots and destroy their active beacon objects. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

StageBeaconObj **StageBeaconGroup_Dtor(StageBeaconObj **beacons)
{
    for (s32 slot_idx = 0; slot_idx < STAGE_BEACON_SLOTS; slot_idx++) {
        if (beacons[slot_idx]) {
            void *flag_store = g_StageFlagStoreD;
            s32 obj_key;
            FieldObj_BuildKey(&obj_key, beacons[slot_idx]);
            *StageFlagStore_GetEntry(flag_store, &obj_key) = 0;
        }
    }
    for (u16 del_idx = 0; del_idx < STAGE_BEACON_SLOTS; del_idx++) {
        if (beacons[del_idx]) {
            delete beacons[del_idx];
            beacons[del_idx] = 0;
        }
    }
    return beacons;
}

#ifdef __cplusplus
}
#endif
