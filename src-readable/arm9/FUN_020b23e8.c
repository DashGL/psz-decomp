// FUN_020b23e8 - readable. matched: src/arm9/FUN_020b23e8.c
/* Select and return a random room ID from a non-empty room bucket, or -1 when empty. */
#include <psz_ui_v2.h>

s32 RoomBucket_PickRandomRoom(RoomBucket *bucket)
{
    if (bucket->count > 0)
        return bucket->room_ids[AreaGen_RandBounded(bucket->count)];
    return ROOM_PICK_NONE;
}
