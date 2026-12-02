// FUN_020b238c - readable. matched: src/arm9/FUN_020b238c.c
/* Append room_id to a 7-entry RoomBucket when capacity permits. */
#include <psz_shop_ui.h>

void RoomBucket_Push(RoomBucket *bucket, u32 room_id)
{
    int used = bucket->count;

    if (used < ROOM_BUCKET_CAPACITY) {
        bucket->entries[used] = room_id;
        bucket->count++;
    }
}
