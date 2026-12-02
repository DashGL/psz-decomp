// FUN_020b23a0 - readable. matched: src/arm9/FUN_020b23a0.c
/* Sum the remaining free exit capacity (up to 2 per room) across all rooms in a bucket. */
#include <psz_ui_v2.h>

s32 RoomBucket_CountFreeExits(RoomBucket *bucket, void *room_table)
{
    s32 free_exits = 0;
    s32 idx;

    for (idx = 0; idx < bucket->count; idx++) {
        RoomNodeEntry *node = RoomTable_Get(room_table, bucket->room_ids[idx]);

        if (node && node->exit_count < ROOM_EXIT_CAP)
            free_exits += ROOM_EXIT_CAP - node->exit_count;
    }
    return free_exits;
}
