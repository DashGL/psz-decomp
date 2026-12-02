// FUN_02032fc4 - readable. matched: src/arm9/FUN_02032fc4.c
/* Test whether door_idx [0, 4) on an AreaRoomRecord has any bit in mask set. */
#include <psz_scene.h>

int AreaRoomRecord_HasDoorMask(AreaRoomRecord *room, int door_idx, u32 mask)
{
    if (door_idx >= 0 && door_idx < AREA_NEIGHBOR_COUNT) {
        if (room->door_masks[door_idx] & mask)
            return 1;
        return 0;
    }
    return 0;
}
