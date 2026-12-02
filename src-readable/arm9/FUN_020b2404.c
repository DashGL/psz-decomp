// FUN_020b2404 - readable. matched: src/arm9/FUN_020b2404.c
/* Swap-remove room_id from bucket and return 1 if found, otherwise 0. */
#include <psz_shop_ui.h>

int RoomBucket_Remove(RoomBucket *bucket, u32 room_id)
{
    int used = bucket->count;
    int slot_idx;

    for (slot_idx = 0; slot_idx < used; slot_idx++) {
        if (bucket->entries[slot_idx] == room_id) {
            bucket->entries[slot_idx] = bucket->entries[used - 1];
            bucket->count = bucket->count - 1;
            return 1;
        }
    }
    return 0;
}
